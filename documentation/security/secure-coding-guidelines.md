# Secure coding guidelines

## General

- Treat all external input as hostile: cloud responses, peer frames, deep links,
  intent extras, clipboard, file names.
- Fail closed. If authorisation or crypto state is uncertain, refuse the
  connection and log locally (without secrets).
- Never log secrets, tokens, private keys, full identifiers of peers, or raw
  traffic. Use redaction helpers.
- Least privilege for permissions and tokens; request Android runtime
  permissions only when needed.

## Android / Kotlin

- Use `VpnService.Builder` carefully: never route traffic without explicit user
  consent; per-app isolation by default; no global routes unless requested.
- Store keys in Android Keystore (`AndroidKeyStore`); never in SharedPreferences
  in plaintext; use `EncryptedSharedPreferences`-style protection where needed.
- Do not use `WebView` for authentication unless using Custom Tabs; validate
  deep-link/redirect URIs against an allowlist.
- Keep `android:allowBackup="false"` (set in the manifest).
- Do not export components (`android:exported`) unless a documented IPC
  contract exists with permission protection.
- Release builds: `isMinifyEnabled = true`; do not disable R8 checks.
- No dynamic code loading; no reflection on untrusted class names.

## C++17 / NDK

- No exceptions across JNI; use `netbridge::common::Status` or return codes.
- Validate every length before allocation/copy (see `FrameCodec`).
- Prefer `std::array`/`std::vector`/`std::string_view`; avoid raw owning pointers.
- Compile with all warnings as errors (already enforced) and sanitizers in CI.
- JNI functions must check for pending exceptions and null pointers; release
  local references appropriately; never cache `JNIEnv*` across threads.
- Zero-length or oversized input must be handled explicitly, not assumed.
- No custom cryptography; call audited libraries. Mark any new cryptographic
  dependency in the threat model.

## Secrets and configuration

- `.env` files are git-ignored; only `.env.example` / `.env.sample` templates
  with placeholders are committed.
- Use GitHub repository/organisation secrets in workflows; never echo them.
- If a secret is committed: rotate immediately, remove from history (BFG/filter-repo),
  and confirm via gitleaks and GitHub secret scanning.

## Dependencies and supply chain

- Add dependencies only via `gradle/libs.versions.toml` with a justification
  comment; check licence, size and vulnerability status.
- Pin actions by full commit SHA (already the convention in `.github/workflows`).
- Never disable a security check inline without an adjacent justification
  comment and review approval.

## Error handling and messaging

- User-facing messages must be actionable ("Pairing rejected: device not
  authorised") and never reveal stack traces or key material.
- Log levels: `ERROR` for actionable failures, `WARN` for recoverable, `INFO`
  for lifecycle; `DEBUG` must be off in release builds.

## Review checklist

- [ ] Inputs validated at every boundary
- [ ] No secrets in code, logs or commit history
- [ ] Explicit authorisation for new connection paths
- [ ] Tests updated (including negative and malformed-input cases)
- [ ] Threat model updated if attack surface changed
- [ ] No new large/unnecessary dependency
