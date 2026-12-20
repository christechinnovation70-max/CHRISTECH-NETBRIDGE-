# CI/CD workflows

All workflows use GitHub-hosted `ubuntu-24.04` runners, least-privilege
`permissions`, `concurrency` groups (obsolete runs cancel), and actions pinned
to full commit SHAs. They run on pull requests and relevant pushes.

| Workflow | File | Triggers | What it does |
|---|---|---|---|
| **Build & Test** | `.github/workflows/build.yml` | PRs, pushes to `main`, manual | Wrapper validation → JDK 17 → Gradle cache → `assembleDebug` (Kotlin + NDK/CMake for `armeabi-v7a`, `arm64-v8a`) → Android lint → host JNI build (`scripts/build-host-jni.sh`) → all Kotlin unit tests (including real JNI calls into `libnetbridge.so`) → uploads APK + reports |
| **Native C++17** | `.github/workflows/native.yml` | PRs, pushes to `main`, manual | CMake configure validation → build & run GoogleTest suite with ASan + UBSan → host JNI library build → clang-tidy 18 → clang-format check |
| **Quality** | `.github/workflows/quality.yml` | PRs, pushes to `main`, manual | Spotless (`spotlessCheck`) → clang-format → actionlint (pinned binary, checksum verified) → yamllint → shellcheck |
| **Security** | `.github/workflows/security.yml` | PRs, pushes to `main`, weekly, manual | gitleaks secret detection → Dependency graph access probe + Dependency Review (PRs, blocking) → OSV-Scanner (scheduled/PR) |
| **CodeQL** | `.github/workflows/codeql.yml` | PRs to `main`, pushes to `main`, weekly, manual | `java-kotlin` (manual Gradle build) + `c-cpp` (`build-mode: none`) |

## Workflow design notes

- **Build & Test** runs `assembleDebug` before lint and tests so Kotlin
  compilation errors surface first with `--stacktrace`.
- **Native tests** run under AddressSanitizer + UndefinedBehaviorSanitizer with
  `-fno-sanitize-recover=all`, so any memory/UB error fails the job.
- **clang-tidy** runs over production native sources only (tests and the JNI
  glue are compiled by the Android build). Findings in our own headers/sources
  fail the job.
- **CodeQL** must use `build-mode: manual` for `java-kotlin` because Kotlin
  requires a build; `build-mode: none` excludes Kotlin files.
- **gitleaks** scans full history (`fetch-depth: 0`) with the pinned version
  `8.30.1` (`GITLEAKS_VERSION`). `.gitleaks.toml` extends the built-in default
  ruleset (`[extend] useDefault = true`, no rules disabled) and allowlists only
  the exact paths `.env.example` and `.env.sample`. Documentation, workflow,
  build and source files are always scanned — do not add broad path allowlists.
  The extension table must be spelled `[extend]`; `[extends] path = "default"`
  is silently ignored by gitleaks and leaves the scan with zero rules.
- **Dependency review** has a preflight step that calls the same
  `dependency-graph/compare` endpoint with the job token and prints the HTTP
  status plus GitHub's message, because the action's own error text ("Forbidden")
  does not distinguish a disabled Dependency graph from a rate limit or token
  problem. The review itself is **not** wrapped in `continue-on-error`.
- **Build & Test** builds the host JNI library before the Kotlin unit tests so
  `BridgeEngineTest` exercises the real `nativeVersion()`/`nativeLibraryName()`
  JNI calls; `android/vpn-service` still packages the NDK-built
  `libnetbridge.so` for `armeabi-v7a` and `arm64-v8a`.

## Artifacts

| Artifact | Produced by | Contents |
|---|---|---|
| `netbridge-debug-apk` | Build & Test | Debug APK |
| `android-test-reports` | Build & Test | Kotlin test HTML/XML + lint HTML |
| `native-test-results` | Native C++17 | JUnit XML for native tests |

## Repository settings to enable (manual, one-time)

These require repository-admin permission and cannot be created from files:

1. **Settings → Code security:** enable *Dependency graph* (required by the
   Dependency Review job — the job is blocking and probes the compare endpoint
   first to report the real HTTP status), *Secret scanning*, *Push protection*,
   *Dependabot alerts*, *Dependabot security updates*, and *Code scanning*
   (default setup OFF — the CodeQL workflow provides advanced setup).
2. **Settings → Branches:** protect `main`; require the checks
   `Android build & Kotlin tests`, `CMake configure, C++17 tests & clang-tidy`,
   `Formatting (Spotless + clang-format)`, `Workflows, YAML & shell scripts`,
   `Secret detection (gitleaks)`, and CodeQL results before merge.
3. **Labels** (see `documentation/development/labels.md` or create during
   triage): `bug`, `enhancement`, `security`, `android`, `native`, `ci`,
   `documentation`, `dependencies`, `good first issue`.

The setup report (`docs/SETUP-REPORT.md`) records which of these were verified
during the initial environment setup.
