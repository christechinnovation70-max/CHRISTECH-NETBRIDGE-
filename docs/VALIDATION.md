# Validation log (latest)

Branch: `arena/873662ee-christech-netbridge` · PR #1

## Latest PR head — `81b109e` (C++ correctness + documentation review)

**Latest validated code commit = `81b109e8fc370363752665e07e6192671ea1ea79`** (full SHA; short `81b109e`).
All five required workflows and the GitHub-managed dependency submission were
green on the **first attempt** on this commit (no re-run):

The PR head after this record is the docs-only commit `6fe5f75` (adds this
section; all workflows green on it: Build & Test 50938430601, Native C++17
50938430373, Quality 50938430408, Security 50938430933, CodeQL 50938430448,
managed submission 50938420380). Any further docs-only commit on top changes
neither the code nor the conclusions; `81b109e` remains the latest validated
**code** commit.

| Workflow | Result | Run ID |
|---|---|---|
| Build & Test (Android APK, both ABIs, lint, host JNI, Kotlin tests) | ✅ success | [50937881440](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937881440) |
| Native C++17 (CMake configure, ASan+UBSan tests, clang-tidy, clang-format) | ✅ success | [50937881448](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937881448) |
| Quality (format & lint) | ✅ success | [50937881401](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937881401) |
| Security (gitleaks 8.30.1, blocking Dependency Review, OSV-Scanner PR) | ✅ success | [50937882330](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937882330) |
| CodeQL (Analyze java-kotlin + Analyze c-cpp) | ✅ success | [50937881422](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937881422) |
| Automatic Dependency Submission (Gradle) — GitHub-managed | ✅ success | [50937872272](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50937872272) |

`gh pr checks 1` on `81b109e`: all pass; only `OSV-Scanner (scheduled + main)`
is skipped (PR-only skip by design). Dependency review is **blocking** and
passed. No check was disabled, suppressed or weakened to obtain these results.

### What `81b109e` changed (C++ correctness review)

- **FrameCodec** — `encode()` now enforces the 1 MiB `kMaxFrameBytes` cap and
  reports oversized payloads with an explicit `Status` error (no truncation or
  length wrap; output left empty on failure). `decode()` and
  `readHeaderLength()` reset their outputs first so a failed decode never leaves
  stale payload bytes or a stale consumed-byte count. `kHeaderSize` is public.
- **Endpoint::parse** — RFC 1123 DNS label validation, IPv4 literal validation
  (4 octets, 0–255, no leading zeros), full RFC 4291 parser for bracketed IPv6
  literals (single `::`, 8 groups unless compressed, embedded IPv4 only in the
  last group, no zone IDs), rejection of malformed brackets and unbracketed
  IPv6, descriptive error messages, output untouched on failure.
- **Tests** — `frame_codec_test.cpp`: 8 → 13 cases (exact-limit 1 MiB payload,
  limit+1 encode rejection, limit+1 header rejection, stale-output reset,
  header-length reset, no-truncation check). `endpoint_test.cpp`: 9 → 23 cases
  (valid DNS/IPv4/IPv6 shapes, label/octet/bracket/compression negatives).
  Native total: **46 GoogleTest cases** (was 27); all pass plain and under
  ASan + UBSan.
- **Docs** — `documentation/networking/foundation.md`,
  `documentation/architecture/overview.md`,
  `documentation/security/threat-model.md` (T3), `docs/SETUP-REPORT.md`.
- **Preserved:** ARMv7 (`armeabi-v7a`) + `arm64-v8a` in `android/vpn-service`;
  no repository restructuring; no VPN forwarding implemented.

### Local validation of `81b109e` (Arena sandbox)

| Check | Result |
|---|---|
| `scripts/run-native-tests.sh --clean` | ✅ 4/4 executables, 46 GoogleTest cases (3 + 41 + 2 + 1) |
| `scripts/run-native-tests.sh --clean --sanitizers` | ✅ 4/4 under ASan + UBSan |
| `clang-format --dry-run --Werror` (native, sandbox clang-format 23.1.8) | ✅ clean |
| `clang-tidy` on production native sources | ✅ 0 findings |
| `scripts/build-host-jni.sh --clean` | ✅ `libnetbridge.so` exports both JNI symbols |
| Behavioural diff vs old `Endpoint::parse` | 17/17 previously accepted malformed inputs are now rejected |

Toolchain pins are unchanged: JDK 17 · Gradle Wrapper 9.4.1 · AGP 9.2.1 ·
Kotlin 2.4.21 · compileSdk/targetSdk 37 · minSdk 24 · Build Tools 36.0.0 ·
NDK 27.3.13750724 · CMake 3.31.5 · C++17 · core-ktx 1.17.0 · JUnit 4.13.2 ·
Spotless 8.12.0 · ktlint 1.8.0 · GoogleTest 1.18.0 · gitleaks 8.30.1 ·
actionlint 1.7.12.

## Earlier validated commits (superseded — kept for the audit trail)

Every commit below was fully green when it was the PR head; they are **not** the
current head. The latest validated commit is `81b109e` above.

- **`34ea0d8`** — previous head before the C++ review; all five workflows plus
  managed submit-gradle green (50930534645 / 50930534543 / 50930534549 /
  50930534883 / 50930534510 / 50930522129).
- **`c987c02`** — security correction (armed gitleaks + removed broad allowlists), all five workflows green on the first attempt (section S).
- **`522f47c`** — docs-only commit on top of `c987c02` (this file + `docs/SETUP-REPORT.md`), all five workflows green: Build & Test [50647946715](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647946715), Native C++17 [50647946666](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647946666), Quality [50647946650](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647946650) (attempt 2; attempt 1 hit the same transient `spotlessApply` dependency-fetch failure as `ea79296` and passed on re-run with no change), Security [50647946883](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647946883), CodeQL [50647946649](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647946649).
- **`652c130`** — docs-only commit on top of `522f47c`; all five workflows green on the first attempt: Build & Test [50648429088](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50648429088), Native C++17 [50648429077](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50648429077), Quality [50648429100](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50648429100), Security [50648429449](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50648429449), CodeQL [50648429091](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50648429091).
- **`fd87338`, `4264704`** — docs-only commits (GitHub UI settings checklist; milestones/tracking issues note) on top of `652c130`. All five workflows green on both.
- **`ceb4dca`** — docs-only commit on top of `4264704` (records the managed flake). All five workflows green; Quality passed on attempt 2 after the known transient `spotlessApply` failure, and the managed Automatic Dependency Submission passed on attempt 1 (run 50929307532).
- **`4d8b062`** — docs-only commit on top of `ceb4dca`; all five workflows green plus the managed Automatic Dependency Submission (50929851510): Build & Test [50929863262](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50929863262) (attempt 2; attempt 1 hit the documented transient `org.jetbrains.kotlin.jvm:2.4.21` plugin-portal flake), Native C++17 [50929863261](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50929863261), Quality [50929863207](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50929863207), Security [50929863566](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50929863566), CodeQL [50929863227](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50929863227).
- **GitHub-managed workflow:** GitHub now runs an additional dynamic check, **"Automatic Dependency Submission (Gradle)"** (`submit-gradle`, `dynamic/dependency-graph/auto-submission`), which is not in this repository. On `4264704` attempt 1 it failed in `validate-project` (the managed workflow's own Gradle validation step); attempt 2 passed with no code change (run 50928271079).
- **`29da6e9`**, **`b2b2aa1`**, **`1e24005`**, **`9746d62`**, **`92feabe`**, **`f9a7a5c`** — docs-only commits on top of `12fd2c8`, all green (section 0).
- **`12fd2c8`** — the code + workflow changes of the toolchain/JNI correction pass (section 1).

Summary: **PR #1 is green** on `4d8b062` (validated tip), on `ceb4dca`, on `4264704`, on `fd87338`, on `652c130`, on `522f47c`, on `c987c02` and on every commit since `12fd2c8` (Build & Test, Native C++17, Quality, Security incl. blocking Dependency Review, CodeQL, OSV). The PR is OPEN / MERGEABLE and was intentionally **not** merged. Documentation-only commits after `c987c02` do not change the validation conclusions.

## S. Security correction on `c987c02` (gitleaks)

**Two defects were found in the committed `.gitleaks.toml` and fixed in `c987c02`:**

1. **The scan was silently disarmed.** The file used `[extends] path = "default"`.
   Gitleaks only understands `[extend]` with `useDefault = true` (or `path = ...`);
   an `[extends]` table is ignored, so the scan ran with **zero rules** and
   reported "no leaks found" for everything. Proven locally with gitleaks 8.30.1:
   the old config missed a planted GitHub token (`github-pat`) in the repo root;
   the fixed config reports it.
2. **Broad path allowlists hid real files.** The allowlist matched all
   `documentation/*.md` and `.github/workflows/*.yml` files. Proven locally:
   a planted GitHub PAT in `documentation/security/threat-model.md` and a planted
   AWS key in `.github/workflows/build.yml` were both invisible with the old
   allowlist and both reported once removed.

**Fix:** `[extend] useDefault = true` (all default rules enabled, none disabled);
`[[allowlists]]` keeps only the exact paths `.env.example` and `.env.sample`;
`minVersion = "v8.25.0"`; `GITLEAKS_VERSION: '8.30.1'` pinned in `security.yml`
plus a guard step that fails if `[extends]` is present or `useDefault = true`
is missing. No Gitleaks rule, flag or scan mode was disabled, suppressed or
weakened.

**Local validation (gitleaks 8.30.1, the version pinned in CI):**

| Check | Result |
|---|---|
| `gitleaks detect -s . -c .gitleaks.toml --redact` (full git history, 35 commits, ~232 KB of diffs) | ✅ 0 findings, exit 0 |
| Working-tree scan (`--no-git`) with the same config | ✅ 0 findings; docs (`12` files) and workflows (`5` files) are scanned, only `.env.*`, `gradlew*`, `.gitleaks.toml` and `gradle-wrapper.jar` are skipped |
| Control: planted `ghp_…` token at repo root | old config: 0 findings ❌ → fixed config: 1 finding ✅ |
| Control: planted PAT in `documentation/**/*.md` + AWS key in `.github/workflows/*.yml` | old allowlist: 0 findings ❌ → fixed config: 2 findings ✅ |
| Control: `.env.example` with a planted PAT vs `.env.other` | `.env.example` allowlisted, `.env.other` reported ✅ |
| Guard step (negative/positive) | fails on `[extends]`, passes on `[extend] useDefault = true` ✅ |

**GitHub Actions on `c987c02` (all five workflows, first attempt, no re-run):**

| Workflow | Result | Run |
|---|---|---|
| Build & Test | ✅ success | [50647525167](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647525167) |
| Native C++17 | ✅ success | [50647525142](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647525142) |
| Quality (format & lint) | ✅ success | [50647525182](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647525182) |
| Security (gitleaks 8.30.1, blocking Dependency Review, OSV PR) | ✅ success | [50647525712](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647525712) |
| CodeQL (java-kotlin, c-cpp) | ✅ success | [50647525169](https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/actions/runs/50647525169) |

In the Security run on `c987c02`, the `Check gitleaks config is armed` step
passed before the scan, the `Run gitleaks` step reported success with 0 leaks
across full history, and the `gitleaks-results.sarif` artifact grew from 419
bytes (previous commits) to 7155 bytes — consistent with the default rule
set now being loaded. With the same gitleaks 8.30.1 binary and config, the
local run logs `extending config with default config`.

Docs-only commits: `f9a7a5c` (previous tip) was green on 50621087624 / 50621087591 /
50621087574 / 50621087956 / 50621087588.

**Transient GitHub-side flakes observed (all passed on re-run with no code change):**
- `92feabe` Build & Test attempt 1: plugin portal did not return `org.jetbrains.kotlin.jvm:2.4.21` → re-run passed.
- `ea79296` Quality/Formatting attempt 1: `spotlessApply` exited 1 (dependency fetch) → re-run passed.
- `29da6e9` CodeQL attempt 1: `Build Kotlin/Android sources for analysis` (`./gradlew :android:app:assembleDebug`) exited 1 (dependency fetch) → re-run passed.
- `522f47c` Quality/Formatting attempt 1: `spotlessApply` exited 1 (dependency fetch) → re-run passed.
- `4264704` Automatic Dependency Submission (Gradle) attempt 1: `validate-project` failed → re-run passed (managed workflow, no repo change involved).
- `ceb4dca` Quality/Formatting attempt 1: `spotlessApply` exited 1 (dependency fetch) → re-run passed.
- `4d8b062` Build & Test attempt 1: plugin portal did not return `org.jetbrains.kotlin.jvm:2.4.21` → re-run passed.
These are network/dependency-resolution flakes on the hosted runners, not project defects; no workflow logic was weakened. A red run should be re-run once before changing code.

## 0. GitHub Actions — run on `29da6e9` (prior docs-only commit, all green)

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
