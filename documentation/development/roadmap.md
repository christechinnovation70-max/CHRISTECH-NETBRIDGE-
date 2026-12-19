# Development roadmap

This roadmap is deliberately high-level. The current challenge only establishes
the development environment; the application itself starts at M1.

## M0 — Development environment (complete)

- Repository structure, pinned toolchain, Android + native skeletons
- GitHub Actions: build, native tests, quality, security, CodeQL
- Security defaults, templates, documentation

## M1 — Secure device pairing and key management

- Generate device identity keys in Android Keystore (hardware-backed when available)
- Pairing flow with out-of-band verification code
- Explicit authorisation records (no implicit trust)
- Key rotation and revocation
- Instrumented + unit tests for pairing state machine

## M2 — Encrypted transport

- Transport layer over `native/networking` framing: TLS 1.3 via the platform
  or an audited Noise implementation (decision + threat-model entry required)
- Certificate / key pinning for gateway <-> receiver
- Connection monitoring, heartbeat, automatic reconnection using
  `ReconnectPolicy` (exponential backoff already implemented)
- Bandwidth measurement primitives
- Fuzz tests for frame decoding

## M3 — Android VpnService integration

- `VpnService` lifecycle wired to `native/tunnel` via JNI
- Per-app routing and traffic isolation
- Foreground notification, kill-switch behaviour
- Low-end device performance budget (memory, battery, ARMv7 support)

## M4 — Gateway and receiver modules

- Gateway mode exposing authorised services to paired devices
- Receiver mode accepting authorised inbound connections
- Remote gateway connectivity and health telemetry
- Integration tests across the JNI boundary

## M5 — Cloud authentication, coordination and optional relay

- `cloud/authentication`, `cloud/coordination`, `cloud/relay` designs
- `backend/api`, `backend/database` skeleton with migrations
- Optional relay for NAT traversal; must remain optional and end-to-end encrypted
- Compliance review: confirm no bypass of operator billing, access controls or
  network restrictions; any zero-rated/sponsored connectivity requires an
  authorised operator agreement.

## Definition of done for every milestone

- All CI checks green; tests added for behaviour.
- Threat model updated for new attack surface.
- No secrets, no new large dependencies without justification.
- Documentation updated (architecture, networking, security).
