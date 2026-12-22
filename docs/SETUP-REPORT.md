# CHRISTECH NETBRIDGE — Development Environment Setup Report

Date: 2026-12-20 (UTC, correction pass) · Branch: `arena/873662ee-christech-netbridge`
PR: [#1](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/pull/1)
Latest validation results: `docs/VALIDATION.md`

## 1. Status of every component (implemented / tested / planned / placeholder)

The table below replaces the earlier summary so that the status of each
component is unambiguous. "Implemented" means real code exists; "Tested" lists
the evidence that exercises it; "Planned" means only design/documentation
exists; "Placeholder" means a deliberately minimal stub kept so the build
graph compiles and links.

| Component | Status | Evidence / notes |
|---|---|---|
| Gradle multi-module build (`android/app`, `gateway`, `receiver`, `vpn-service`) | **Implemented + tested** | CI Build & Test: `assembleDebug`, lint, unit tests |
| Native C++17 libraries (`native/common`, `networking`, `transport`, `tunnel`) | **Implemented + tested** | GoogleTest suite (46 cases) run on host and in CI with ASan+UBSan; clang-tidy 0 findings |
| `Endpoint::parse` (strict `host:port`: RFC 1123 DNS labels, IPv4 literals, bracketed RFC 4291 IPv6 literals; rejects malformed/unbracketed input) | **Implemented + tested** | `native/networking/tests/endpoint_test.cpp` (23 cases) |
| `FrameCodec` (4-byte BE length prefix, 1 MiB cap enforced on encode **and** decode, `Status` errors, failed decode clears outputs) | **Implemented + tested** | `native/networking/tests/frame_codec_test.cpp` (13 cases) |
| `ReconnectPolicy` (capped exponential backoff) | **Implemented + tested** | `native/networking/tests/reconnect_policy_test.cpp` |
| `Status` (no-exception error type), `version()` | **Implemented + tested** | `native/common/tests/version_test.cpp` |
| `TunnelState` enum + `toString` | **Implemented + tested** | `native/tunnel/tests/tunnel_state_test.cpp` |
| `transport::describeError` error-code → message mapping | **Implemented (small) + tested** | `native/transport/tests/transport_errors_test.cpp`; real TLS/Noise layers are **planned** (M2) |
| JNI library `libnetbridge.so` (Android ABIs) | **Implemented + verified in APK** | Build & Test checks `lib/armeabi-v7a/libnetbridge.so` and `lib/arm64-v8a/libnetbridge.so` inside the debug APK |
| JNI host build for JVM tests (`scripts/build-host-jni.sh`) | **Implemented + tested** | CI builds it and runs `BridgeEngineTest`, which calls `nativeVersion()` / `nativeLibraryName()` |
| Kotlin `NativeBridge` (`System.loadLibrary("netbridge")`, `external fun`) | **Implemented + tested** | `android/vpn-service/src/test/.../BridgeEngineTest.kt` |
| Kotlin `BridgeEngine` (delegates `version()` / `libraryName()` to JNI) | **Implemented + tested** | `BridgeEngineTest`; `AppWiringTest` |
| Kotlin `GatewayModule`, `ReceiverModule` | **Placeholder facades + trivial tests** | Only expose a stable `NAME` constant; no gateway/receiver behaviour yet (M4) |
| Android `MainActivity` | **Minimal launcher** | Shows module names + native version; real UI is **planned** (M1) |
| Android `VpnService` implementation | **Planned** (M3) | Not implemented; no traffic forwarding, no routing rules |
| Secure pairing, key management, device auth | **Planned** (M1) | Documented approaches only; no invented cryptography |
| Encrypted transport (TLS 1.3 / Noise) | **Planned** (M2) | Decision pending; no code |
| Cloud services (`cloud/authentication`, `coordination`, `relay`) | **Placeholder READMEs only** | Out of scope for the environment milestone |
| Backend (`backend/api`, `database`) | **Placeholder READMEs only** | Out of scope for the environment milestone |
| Cross-module `tests/{unit,integration,security}` | **Placeholder READMEs only** | Native and module tests live next to their code |
| CI/CD workflows (5) | **Implemented + run on PR #1** | See `docs/VALIDATION.md` for the latest run links |
| Security automation (gitleaks 8.30.1, Dependency Review, OSV, CodeQL, Dependabot) | **Implemented + run on PR #1** | All green on `81b109e` (latest validated commit); gitleaks now runs with the full default ruleset (section 3a); Dependency Review is blocking (section 4) |
| Formatting / lint tooling (Spotless+ktlint, clang-format/tidy, actionlint, yamllint, shellcheck) | **Implemented + run in CI** | Green on the validated commit |
| Documentation set | **Implemented** | README, DEVELOPMENT, CONTRIBUTING, SECURITY, architecture/networking/security/development docs |

## 2. Pinned toolchain (compatibility-aligned)

The triple **Kotlin 2.4.21 + AGP 9.2.1 + Gradle 9.4.1** is inside the officially
published compatibility matrix (Kotlin docs: KGP 2.4.20–2.4.21 supports Gradle
7.6.3–9.7.0 and AGP 8.5.2–9.3.1; AGP 9.2.1 requires/defaults Gradle 9.4.1).
Full matrix and upgrade path: `documentation/development/toolchain.md`.

| Component | Pin | Reason |
|---|---|---|
| JDK | 17 (Temurin) | AGP 9.2 minimum/default; bytecode target 17 |
| Gradle Wrapper | 9.4.1 + SHA-256 + official 9.4.1 wrapper jar | AGP 9.2.1 minimum/default; inside KGP 2.4.21 range (7.6.3–9.7.0) |
| Android Gradle Plugin | 9.2.1 | Highest AGP inside KGP 2.4.21's supported range that is free of the AGP 9.3.0/9.3.1 lint crash on JDK 17 (issue 522845800, fixed in 9.3.2) |
| Kotlin (KGP) | 2.4.21 | Supported with Gradle 7.6.3–9.7.0 / AGP 8.5.2–9.3.1; avoids Kotlin 2.5.0 because CodeQL bundle 2.27.7 only supports Kotlin < 2.4.30 |
| compileSdk / targetSdk | 37 | AGP 9.2 max API |
| minSdk | 24 | Low-end/older Android 7.0+ devices |
| Build Tools | 36.0.0 | AGP 9.2 default |
| NDK | 27.3.13750724 (r27c) | Preinstalled on GitHub ubuntu-24.04 runners |
| CMake | 3.31.5 (Android SDK), host 3.31.x | Preinstalled on runners |
| C++ | C++17 | Enforced in CMake and Gradle flags |
| GoogleTest | 1.18.0 + SHA-256 | Hash-pinned FetchContent |
| AndroidX core-ktx | 1.17.0 | Minimal dependency surface; builds against compileSdk 37 |
| JUnit | 4.13.2 | Unit tests |
| Spotless / ktlint | 8.12.0 / 1.8.0 | Formatting |
| clang-format / clang-tidy | 18 | Runner-provided |
| actionlint | 1.7.12 + SHA-256 | Workflow lint |
| shellcheck / yamllint | runner / 1.38.0 | Script/YAML lint |

## 3. What the correction pass changed

- **Version alignment:** Gradle Wrapper 9.7.1 → **9.4.1** (official 9.4.1 wrapper
  jar, distribution SHA-256 re-pinned) and AGP 9.3.3 → **9.2.1**; Kotlin stays
  **2.4.21**. All version documentation (README, toolchain, structure,
  troubleshooting, catalog comments) updated together.
- **Complete JNI runtime integration:** added `NativeBridge` (loads
  `libnetbridge.so` via `System.loadLibrary("netbridge")`, declares `external`
  `nativeVersion()` and `nativeLibraryName()`), `BridgeEngine` now calls into
  native code, and `BridgeEngineTest` verifies the real JNI call. Host library
  is built by `scripts/build-host-jni.sh` (`NETBRIDGE_BUILD_HOST_JNI=ON`) and
  exposed to every Gradle `Test` task through `java.library.path`; Android ABIs
  are still built by the NDK (`armeabi-v7a` + `arm64-v8a` preserved).
- **Dependency Review:** removed the `continue-on-error: true` suppression. The
  job is blocking again; a preflight step probes the same
  `dependency-graph/compare` endpoint with the job token and prints the real
  HTTP status and GitHub message (the action's own "Forbidden" text cannot
  distinguish a disabled Dependency graph from a rate limit or token problem).
  Workflow-level `pull-requests: read` added for the PR-event jobs.
- **Setup report:** rewritten to classify implemented / tested / planned /
  placeholder components explicitly (section 1).

## 3a. Final security correction (gitleaks)

- **Defect 1 (silently disarmed scan):** `.gitleaks.toml` used
  `[extends] path = "default"`. Gitleaks only reads `[extend]` with
  `useDefault = true` (or `path = ...`); the `[extends]` table was ignored, so
  the scan ran with zero rules and always passed. Fixed to
  `[extend] useDefault = true`; `minVersion = "v8.25.0"`.
- **Defect 2 (broad allowlists):** allowlist entries for `documentation/*.md`
  and `.github/workflows/*.yml` were removed. Only the exact paths
  `.env.example` and `.env.sample` remain allowlisted.
- **Pinning + guard:** `GITLEAKS_VERSION: '8.30.1'` added to `security.yml` and
  a `Check gitleaks config is armed` step fails the job if `[extends]` is
  present or `useDefault = true` is missing.
- **Evidence (local, gitleaks 8.30.1):** full-history scan → 0 findings;
  planted-token controls show old config = 0 detected, fixed config = detected
  (root, `documentation/*.md`, `.github/workflows/*.yml`), while a planted
  secret in `.env.example` is ignored and the same secret in `.env.other` is
  reported. Docs (12) and workflow (5) files are confirmed scanned.
- **CI:** Security run 50647525712 (gitleaks job 156281397564) success on
  `c987c02`. All five workflows green on that commit on the first attempt.

## 4. Dependency Review investigation (not hidden)

The check failed on PR #1 with `Forbidden -
https://docs.github.com/rest/dependency-graph/dependency-review#get-a-diff-of-the-dependencies-between-commits`.

What was measured on 2026-12-20:

- `GET /repos/.../dependency-graph/compare/main...branch` → **HTTP 200** (expected
  array of 5 added GitHub Actions dependencies); `dependency-graph/sbom` →
  HTTP 200; GraphQL `hasVulnerabilityAlertsEnabled` → `true`. Dependency graph
  is **enabled** on this public repository, so the earlier assumption that the
  feature was disabled was wrong.
- The job token has `contents: read` (the documented permission for the
  endpoint); both authenticated and unauthenticated calls return 200 from the
  sandbox.
- **Re-running the failed job on the same commit (`c1b8a2d`, run 50513437642,
  attempt 2) succeeded with no workflow change** (job 156185763883, 2026-12-20
  11:05 UTC). The 403 was therefore transient — consistent with the action's
  documented note that a 403 can indicate a rate limit or temporary access
  restriction rather than a disabled Dependency graph.
- Because the check now runs without suppression, any recurrence will fail the
  PR and the preflight step will report the HTTP status and GitHub's message.

## 5. Checks executed and verified

See `docs/VALIDATION.md` for the exact run IDs and the latest status on the
correction commit. Summary at the time of writing:

- **GitHub Actions:** all five workflows are green on the latest validated
  commit `81b109e` — Build & Test 50937881440, Native C++17 50937881448,
  Quality 50937881401, Security 50937882330 (gitleaks 8.30.1 with the default
  ruleset armed, blocking Dependency Review, OSV-Scanner), CodeQL 50937881422
  (java-kotlin + c-cpp); the managed Automatic Dependency Submission also
  passed (50937872272). All on the first attempt, none suppressed. Earlier
  heads (`34ea0d8`, `c987c02`, `12fd2c8`, …) were green when validated; the
  latest validated commit is `81b109e`.
  Details and step-level evidence in `docs/VALIDATION.md`.
- Local (Arena sandbox): CMake + Ninja + ctest (46 GoogleTest cases) with and
  without ASan/UBSan; host JNI build (`scripts/build-host-jni.sh`); clang-format
  23.1.8 (sandbox) clean; clang-tidy 0 findings; shellcheck; yamllint.
  Spotless/ktlint and all Android/NDK/CodeQL/OSV checks ran on GitHub
  Actions because the sandbox has no Android SDK and no access to
  `dl.google.com`/`services.gradle.org`. Gitleaks 8.30.1 was obtained from the
  npm registry (GitHub release assets are blocked in the sandbox) and run
  locally against the working tree and full history (section 3a).

## 6. Remaining limitations

- **Repository admin settings** (secret scanning, push protection, Dependabot
  alerts, branch protection) still require the repository admin UI; steps are in
  `documentation/development/ci-cd.md`.
- **Release signing / `assembleRelease`** is not configured (keystore must come
  from CI secrets).
- **Instrumented Android tests** are not configured (no emulator).
- **Cloud/backend and cross-module `tests/`** remain README placeholders by
  design.
- **Not implemented in this pass (intentionally):** VPN traffic forwarding,
  `VpnService` lifecycle, any zero-balance/carrier access (compliance
  constraint), production cloud services.
