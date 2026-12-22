# Threat model (environment stage)

Status: initial. Updated whenever a milestone adds attack surface.

## Assets

| Asset | Sensitivity |
|---|---|
| Device identity / pairing private keys | Critical — compromise allows impersonation |
| Session traffic between gateway and receiver | High — confidentiality and integrity |
| Authorisation records (which peers are allowed) | High — must not be forgeable |
| Cloud credentials (auth/coordination/relay) | High |
| User's network metadata (endpoints, timings) | Medium — privacy |

## Trust boundaries

1. **Device ↔ Android OS** — app sandbox; keys protected by Android Keystore.
2. **Device ↔ Peer device** — untrusted network; everything crosses an
   authenticated, encrypted channel.
3. **Device ↔ Cloud** — TLS 1.2+/1.3 only; tokens stored encrypted at rest.
4. **Cloud ↔ Backend** — mTLS or signed tokens; least privilege per service.
5. **Build pipeline ↔ Repository** — pinned actions, pinned wrapper, dependency
   review, secret scanning, CodeQL.

## Threats and mitigations

| # | Threat | Mitigation | Where |
|---|---|---|---|
| T1 | Impersonation of a paired peer | Device identity keys in Keystore; mutual auth; key fingerprint verification at pairing | M1/M2 |
| T2 | Man-in-the-middle on network | TLS 1.3 / Noise with pinning or Out-of-Band authenticated keys; no "accept any cert" | M2 |
| T3 | Malformed frames → memory exhaustion | `FrameCodec` length cap (1 MiB) enforced on encode (explicit error) and on decode before allocation; failed decode clears outputs; strict `Endpoint::parse` (DNS label / IPv4 / bracketed IPv6 validation) | implemented |
| T4 | Unauthorised device connecting | Explicit authorisation per device; reject unknown pairs by default | M1 |
| T5 | Replay of messages | Nonces/counters in the chosen transport protocol; monotonic sequence numbers | M2 |
| T6 | Secrets committed to Git | gitleaks on push/PR, `.gitignore`, `.env.example`, secret scanning + push protection | implemented |
| T7 | Malicious dependency / action | Dependabot, dependency review, OSV-Scanner, SHA-pinned actions, pinned wrapper | implemented |
| T8 | SQL injection / input abuse (backend) | Parameterised queries only; validate external inputs; never concatenate SQL | M5 |
| T9 | Credential stuffing / brute force on cloud auth | Rate limits, lockouts, MFA-ready auth provider | M5 |
| T10 | Information disclosure via logs | Never log keys/tokens; redact endpoints; debug logging off in release | all stages |
| T11 | Reverse engineering / tampering of APK | R8 minification, release signing, Keystore hardware-backed keys | M1+ |
| T12 | Abuse to bypass operator billing/access controls | Design review + code review; compliance constraint documented in README/SECURITY/networking docs | all stages |

## Out of scope at this stage

- Full penetration-testing reports (planned before public release).
- Server-side cloud hardening specifics (arrives with M5).

## Assumptions

- Android Keystore is available and hardware-backed on modern devices; software
  fallback is still protected by the OS app sandbox.
- The chosen transport library's cryptography is trusted as audited; we do not
  implement primitives ourselves.

## Review checklist for new features

1. New attack surface listed in this table?
2. Does it require explicit user authorisation?
3. Are all inputs validated at the boundary (Kotlin and native)?
4. Are errors handled without leaking secrets or internal details?
5. Are new dependencies reviewed for licence and vulnerabilities?
