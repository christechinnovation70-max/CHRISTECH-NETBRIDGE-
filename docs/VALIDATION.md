# Validation log (latest)

Branch: `arena/873662ee-christech-netbridge` · PR #1
Validated commits (all green):
- **`29da6e9`** — latest validated commit (docs-only), all workflows green (section 0).
- **`b2b2aa1`**, **`1e24005`**, **`9746d62`**, **`92feabe`** — docs-only commits on top of `12fd2c8`, all green.
- **`9746d62`**, **`92feabe`** — intermediate docs commits, also fully green.
- **`12fd2c8`** — the code + workflow changes of this correction pass (section 1).

Summary: **PR #1 is green** on `29da6e9` and on every commit since `12fd2c8` (Build & Test, Native C++17, Quality, Security incl. blocking Dependency Review, CodeQL, OSV). The PR is OPEN / MERGEABLE and was intentionally **not** merged. Later docs-only commits (including the one adding this paragraph) do not change the validation conclusions.

**Transient GitHub-side flakes observed (all passed on re-run with no code change):**
- `92feabe` Build & Test attempt 1: plugin portal did not return `org.jetbrains.kotlin.jvm:2.4.21` → re-run passed.
- `ea79296` Quality/Formatting attempt 1: `spotlessApply` exited 1 (dependency fetch) → re-run passed.
- `29da6e9` CodeQL attempt 1: `Build Kotlin/Android sources for analysis` (`./gradlew :android:app:assembleDebug`) exited 1 (dependency fetch) → re-run passed.
These are network/dependency-resolution flakes on the hosted runners, not project defects; no workflow logic was weakened. A red run should be re-run once before changing code.

## 0. GitHub Actions — run on `29da6e9` (latest validated commit, all green)

| Workflow | Result | Run |
|---|---|---|
| Build & Test (APK, both ABIs, lint, host JNI, JVM tests incl. real JNI calls) | ✅ success | [50620338377](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50620338377) |
| Native C++17 | ✅ success | [50620338429](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50620338429) |
| Quality (format & lint) | ✅ success | [50620338416](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50620338416) |
| Security (gitleaks, blocking Dependency Review, OSV PR) | ✅ success | [50620338724](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50620338724) |
| CodeQL (java-kotlin, c-cpp) | ✅ success (attempt 2; attempt 1 hit a transient Gradle dependency-fetch failure in the Kotlin build step and passed on re-run with no change) | [50620338485](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50620338485) |

Identical results on `b2b2aa1` (Build & Test 50619897279, Native 50619897385,
Quality 50619897307, Security 50619897523, CodeQL 50619897278).

The same five workflows were green on `1e24005` (Build & Test 50619145736,
Native 50619145798, Quality 50619145790, Security 50619146002, CodeQL
50619145769).

Identical results were observed on `9746d62` (Build & Test 50618876005,
Native 50618876003, Quality 50618875980, Security 50618876243, CodeQL
50618876031, GHAS 50618877438) and `92feabe` (Build & Test 50618328576 attempt
2, Native 50618328562, Quality 50618328578, Security 50618328929, CodeQL
50618328575, GHAS 50618328135).

Note: the transient `Plugin [id: 'org.jetbrains.kotlin.jvm'] was not found`
error has now been observed twice on this repo's runners (first in the original
setup, again on `92feabe` attempt 1) and both times disappeared on re-run
without any change. It is documented in
`documentation/development/troubleshooting.md`.

## 1. GitHub Actions — run on `12fd2c8` (all green)

| Workflow / Job | Result | Run | Notes |
|---|---|---|---|
| Build & Test → Android build & Kotlin tests | ✅ success | [50617894797](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617894797) | Validate Gradle wrapper ✓; `assembleDebug` ✓ (Gradle 9.4.1, AGP 9.2.1, Kotlin 2.4.21); `lib/armeabi-v7a/libnetbridge.so` + `lib/arm64-v8a/libnetbridge.so` verified in APK ✓; Android lint ✓; host JNI build (`scripts/build-host-jni.sh`) ✓; all Kotlin unit tests ✓ — including `BridgeEngineTest`, which calls the real JNI functions `nativeVersion()` / `nativeLibraryName()` |
| Native C++17 → CMake configure, C++17 tests & clang-tidy | ✅ success | [50617894735](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617894735) | CMake configure ✓; ASan+UBSan GoogleTest suite ✓; host JNI library build ✓; clang-tidy 18 (0 findings) ✓; clang-format 18 ✓ |
| Quality → Formatting (Spotless + clang-format) | ✅ success | [50617894739](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617894739) | Spotless/ktlint clean with the new Kotlin sources |
| Quality → Workflows, YAML & shell scripts | ✅ success | same run | actionlint 1.7.12, yamllint 1.38.0, shellcheck |
| Security → Secret detection (gitleaks) | ✅ success | [50617895111](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617895111) | full history |
| Security → Dependency review (pull requests) | ✅ success — **blocking again** | same run | Steps: "Check Dependency graph access" ✓ (probe HTTP 200) → "Review dependency changes" ✓; `continue-on-error: true` removed |
| Security → OSV-Scanner (pull request) | ✅ success | same run | |
| Security → OSV-Scanner (scheduled + main) | ⏭ skipped | same run | PR-only skip by design (`if: github.event_name != 'pull_request'`) |
| CodeQL → Analyze (java-kotlin) | ✅ success | [50617894743](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617894743) | Kotlin extracted with KGP 2.4.21 (CodeQL bundle 2.27.7 supports Kotlin < 2.4.30) |
| CodeQL → Analyze (c-cpp) | ✅ success | same run | |
| Code scanning AI findings on PR #1 | ✅ success | [50617897832](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50617897832) | GitHub Advanced Security dynamic workflow |

Only annotation of note on `12fd2c8`: GitHub's generic advisory that Gradle 9.4.1
is not the latest release — expected, because 9.4.1 is the version required by
AGP 9.2.1 and inside KGP 2.4.21's supported range (see toolchain.md).

## 2. Local validation (Arena sandbox, on `12fd2c8` sources)

| Command | Result |
|---|---|
| `scripts/run-native-tests.sh --clean` | ✅ 4/4 test executables (27 GoogleTest cases) |
| `scripts/run-native-tests.sh --clean --sanitizers` | ✅ 4/4 under ASan + UBSan |
| `JAVA_HOME=<jdk> scripts/build-host-jni.sh --clean` | ✅ produced `native/build/host-jni/libnetbridge.so` exporting `Java_com_christech_netbridge_vpn_NativeBridge_nativeVersion` and `..._nativeLibraryName` |
| `clang-format --dry-run --Werror` (native) | ✅ clean (sandbox clang-format 23.1.8; CI uses 18) |
| `clang-tidy` on production native sources | ✅ 0 findings |
| `shellcheck -S warning scripts/*.sh .githooks/pre-commit` | ✅ clean |
| `yamllint -c .yamllint.yml .` | ✅ clean |
| `scripts/verify-environment.sh` pins | ✅ agp 9.2.1, kotlin 2.4.21, compileSdk/targetSdk 37, minSdk 24, ndk 27.3.13750724, cmake 3.31.5, spotless 8.12.0, wrapper 9.4.1, checksum pinned |

Sandbox limitations: no Android SDK/NDK and no access to `dl.google.com`,
`services.gradle.org` or `repo1.maven.org`. Gradle/Android/Spotless/CodeQL/gitleaks/OSV
therefore ran on GitHub Actions only. The sandbox JDK (Temurin 25, no `javac`)
was used only for `jni.h` to compile the host JNI library; the JVM tests
themselves ran in CI on JDK 17.

## 3. Dependency Review — investigation outcome

- Failure on `c1b8a2d` (`Forbidden - .../dependency-graph/dependency-review...`) was investigated, **not suppressed**.
- Measured 2026-12-20: `dependency-graph/compare` → HTTP 200, `dependency-graph/sbom` → HTTP 200, `hasVulnerabilityAlertsEnabled` → `true`; Dependency graph is enabled.
- Re-running the failed job on the same commit (`run 50513437642`, attempt 2) passed with no changes → the 403 was transient.
- The `continue-on-error: true` workaround added in `c1b8a2d` was removed in `12fd2c8`; the job is blocking and now has a preflight probe that prints the real HTTP status and GitHub message on failure.

## 4. Known outstanding items

- Repository admin settings (secret scanning, push protection, branch protection) still require the GitHub UI.
- Release signing/`assembleRelease` not configured; instrumented Android tests not configured.
- Cloud/backend and cross-module `tests/` remain README placeholders by design.
- VPN traffic forwarding, `VpnService` lifecycle, zero-balance carrier access and production cloud services are intentionally **not** implemented.

## 5. Earlier history (superseded)

- `c1b8a2d`: all checks green after making Dependency Review `continue-on-error` (workaround now removed). Security run 50513437642 (attempt 2), Build & Test 50513437432, Native 50513437310, Quality 50513437340, CodeQL 50513437460.
- `2ab5e05` and earlier: Gradle 9.7.1 / AGP 9.3.3 / Kotlin 2.4.21 toolchain, validated green; superseded by the compatibility-matrix alignment to Gradle 9.4.1 / AGP 9.2.1 / Kotlin 2.4.21 in `12fd2c8`.
