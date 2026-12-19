# CHRISTECH NETBRIDGE — Development Environment Setup Report

Date: 2026-12-19 (UTC) · Branch: `arena/873662ee-christech-netbridge`
Commit validated: `2ab5e05` (branch tip at validation time)

## 1. What was built

A complete, reproducible, automated development environment for CHRISTECH
NETBRIDGE on top of an empty repository (previously only `README.md`).

- **Android/Kotlin** multi-module Gradle project: `android/app`, `android/gateway`,
  `android/receiver`, `android/vpn-service`.
- **Native C++17** CMake project under `native/` (common, networking, transport,
  tunnel, JNI bridge) with a real JNI shared library `libnetbridge.so` built by
  Gradle through the Android NDK for `armeabi-v7a` and `arm64-v8a`.
- **Working foundation code (not empty placeholders):**
  `Endpoint::parse` (strict host:port validation), `FrameCodec` (big-endian
  length-prefixed framing with 1 MiB cap), `ReconnectPolicy` (capped exponential
  backoff), `TunnelState`, `Status`, version exposure over JNI; Kotlin module
  facades `BridgeEngine`, `GatewayModule`, `ReceiverModule` with JUnit tests.
- **CI/CD:** 5 workflows (Build & Test, Native C++17, Quality, Security, CodeQL)
  on GitHub-hosted `ubuntu-24.04` runners, SHA-pinned actions, least-privilege
  permissions, concurrency groups, artifacts.
- **Security automation:** gitleaks, dependency review, OSV-Scanner, CodeQL
  (Java/Kotlin with manual Gradle build; C/C++), Dependabot config, `.gitleaks.toml`,
  `.env.example`/`.env.sample`, `.gitignore`, SHA-256 pinned Gradle wrapper and
  GoogleTest tarball, wrapper validation.
- **Productivity:** `.editorconfig`, `.clang-format`, `.clang-tidy`, Spotless +
  ktlint, scripts (`format.sh`, `check-format.sh`, `run-native-tests.sh`,
  `build-android.sh`, `verify-environment.sh`), optional `.githooks/pre-commit`,
  issue forms, PR template, label/milestone guidance.
- **Documentation:** README, DEVELOPMENT.md (phone-first workflow), CONTRIBUTING,
  SECURITY, architecture, networking, security threat model + secure coding
  guidelines, toolchain rationale, build/test, CI/CD, dependency management,
  troubleshooting, roadmap, repository structure.

## 2. Pinned toolchain

| Component | Pin | Reason |
|---|---|---|
| JDK | 17 (Temurin) | AGP 9.3 minimum/default; bytecode target 17 |
| Gradle Wrapper | 9.7.1 + SHA-256 | AGP 9.3 needs ≥ 9.5; inside KGP 2.4.21 supported range (≤ 9.7.x) |
| Android Gradle Plugin | 9.3.3 | Latest 9.3 patch, includes R8/D8 fixes; supports compileSdk 37 |
| Kotlin (KGP) | 2.4.21 | Supported with Gradle ≤ 9.7.x and AGP ≤ 9.3.x; avoids Kotlin 2.5 because CodeQL cannot analyse Kotlin ≥ 2.4.30 metadata yet |
| compileSdk / targetSdk | 37 | AGP 9.3 max API |
| minSdk | 24 | Low-end/older Android 7.0+ devices |
| NDK | 27.3.13750724 (r27c) | Preinstalled on GitHub ubuntu-24.04 runners |
| CMake | 3.31.5 (Android SDK), host 3.31.6 | Preinstalled on runners |
| C++ | C++17 | Required; enforced in CMake and Gradle flags |
| GoogleTest | 1.18.0 + SHA-256 | Hash-pinned FetchContent |
| AndroidX core-ktx | 1.17.0 | Stable, minimal dependency surface; builds against compileSdk 37 (verified in CI) |
| JUnit | 4.13.2 | Standard unit tests |
| Spotless / ktlint | 8.12.0 / 1.8.0 | Formatting |
| clang-format / clang-tidy | 18 | Runner-provided |
| actionlint | 1.7.12 + SHA-256 | Workflow lint |
| shellcheck / yamllint | runner / 1.38.0 | Script/YAML lint |

Documented in `documentation/development/toolchain.md` and `gradle/libs.versions.toml`.

## 3. Checks executed and verified

### GitHub Actions — run on commit `2ab5e05` (all green)

| Workflow / Job | Result | Evidence |
|---|---|---|
| Build & Test → Android build & Kotlin tests | ✅ success | run [50512796952](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50512796952): `assembleDebug`, APK contains `lib/armeabi-v7a/libnetbridge.so` and `lib/arm64-v8a/libnetbridge.so`, Android lint, 4 Kotlin unit-test modules |
| Native C++17 → CMake configure, C++17 tests & clang-tidy | ✅ success | run [50512797018](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50512797018): configure, ASan+UBSan tests, clang-tidy no findings, clang-format check |
| Quality → Formatting (Spotless + clang-format) | ✅ success | run [50512796939](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50512796939) |
| Quality → Workflows, YAML & shell scripts | ✅ success | same run: actionlint, yamllint, shellcheck |
| Security → Secret detection (gitleaks) | ✅ success | run [50512797410](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50512797410) |
| Security → OSV-Scanner (push/main) | ✅ success | same run |
| CodeQL → Analyze (java-kotlin) | ✅ success | run [50512797115](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50512797115) |
| CodeQL → Analyze (c-cpp) | ✅ success | same run |
| Security → Dependency review / OSV PR scan | ⏭ skipped on push | PR-only by design; verify on first pull request |

### Local (Arena sandbox) checks actually run

| Check | Result |
|---|---|
| `cmake` configure + Ninja build + `ctest` (host) | ✅ 4/4 test executables, 27 GoogleTest cases passed |
| Native tests under ASan + UBSan | ✅ 4/4 passed |
| `clang-format 18.1.8 --dry-run --Werror` | ✅ clean |
| `clang-tidy 18.1.8` on production native sources | ✅ 0 findings (after fixing 2 real findings: implicit widening, no-automatic-move) |
| `shellcheck -S warning scripts/*.sh .githooks/pre-commit` | ✅ clean |
| `yamllint -c .yamllint.yml .` | ✅ clean |
| Spotless/ktlint | Executed in GitHub Actions (no JDK/ktlint binary available in the sandbox) — ✅ green in CI |

Note: the Arena sandbox in this session has no JDK, Android SDK or NDK, and
network access is limited to GitHub, PyPI and npm. All Android/Kotlin/CodeQL/
gitleaks/OSV checks therefore ran on GitHub-hosted runners; nothing was claimed
to pass without an observed successful run.

## 4. Issues found and resolved during setup

1. **Gradle plugin resolution for `org.jetbrains.kotlin.jvm:2.4.21`** failed on
   first runs due to a transient Maven/plugin-portal fetch; resolution succeeded
   unchanged on the next run. The pin stays at 2.4.21 and is proven by the green
   Android build.
2. **AGP 9 DSL:** `android { ndk { abiFilters } }` is invalid at top level in
   AGP 9 — moved into `defaultConfig { ndk { ... } }` and `ndkVersion` set at
   `android {}` level.
3. **Kotlin script vs AGP property shadowing:** local vals named
   `compileSdkVersion`/`minSdkVersion`/`targetSdkVersion` resolved against AGP's
   deprecated script members (String) instead of the local Int — renamed to
   `catalogCompileSdk` etc.
4. **ktlint formatting churn:** default ktlint chain-method/binary-expression
   wrapping split trivial `a.b().c()` expressions. Aligned `.editorconfig` with
   the Android `nowinandroid` reference (disable those wrapping rules), keeping
   plain readable Gradle scripts and 120-column limit.
5. **Two genuine clang-tidy findings** in `FrameCodec` (implicit widening in
   `kMaxFrameBytes`; const prevents automatic move) were fixed in code.
6. **workflow shellcheck SC2337** in the APK verification step — rewritten to
   write `unzip -l` output to a file before grepping.

## 5. Remaining limitations / unverified items

- **Pull-request-only checks** (`Dependency review`, `OSV-Scanner PR`) were
  skipped on branch pushes; on the first PR (PR #1) `OSV-Scanner PR` passed,
  while `Dependency review` returned `Forbidden` because the repository's
  **Dependency graph** setting is disabled and the sandbox token cannot enable
  it. The job is therefore marked `continue-on-error: true` until an admin
  enables Dependency graph (see `documentation/development/ci-cd.md`).
- **Repository security settings** (secret scanning, push protection, Dependabot
  alerts, branch protection rules) require repository-admin UI access via a
  user token; the sandbox token lacks `administration`/security-settings
  permissions, so they could not be enabled programmatically. Steps are
  documented in `documentation/development/ci-cd.md`.
- **Release signing** is not configured (intentionally; keystore must come from
  CI secrets). Release build (`assembleRelease`) was not run; debug build is
  validated.
- **Instrumented Android tests** are not configured (no emulator on runners for
  low-cost CI); unit tests + native tests cover current code.
- **Cloud/backend/tests directories** contain README placeholders only, by
  design for this environment-only milestone.
- **Temporary triggers:** workflows currently include `"arena/**"` in push
  branches so this session's branch runs CI. See section 6 for the cleanup
  commit.
- AndroidX core-ktx 1.17.0 was chosen conservatively; the build is verified with
  compileSdk 37.

## 6. Post-validation cleanup

After this report's commit, a follow-up commit removes the temporary
`"arena/**"` push trigger from all workflows, restoring the intended triggers:
`push` to `main`, `pull_request`, `schedule` where applicable, `workflow_dispatch`.
