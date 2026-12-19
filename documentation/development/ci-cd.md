# CI/CD workflows

All workflows use GitHub-hosted `ubuntu-24.04` runners, least-privilege
`permissions`, `concurrency` groups (obsolete runs cancel), and actions pinned
to full commit SHAs. They run on pull requests and relevant pushes.

| Workflow | File | Triggers | What it does |
|---|---|---|---|
| **Build & Test** | `.github/workflows/build.yml` | PRs, pushes to `main`, manual | Wrapper validation → JDK 17 → Gradle cache → `assembleDebug` (Kotlin + NDK/CMake for `armeabi-v7a`, `arm64-v8a`) → Android lint → all Kotlin unit tests → uploads APK + reports |
| **Native C++17** | `.github/workflows/native.yml` | PRs, pushes to `main`, manual | CMake configure validation → build & run GoogleTest suite with ASan + UBSan → clang-tidy 18 → clang-format check |
| **Quality** | `.github/workflows/quality.yml` | PRs, pushes to `main`, manual | Spotless (`spotlessCheck`) → clang-format → actionlint (pinned binary, checksum verified) → yamllint → shellcheck |
| **Security** | `.github/workflows/security.yml` | PRs, pushes to `main`, weekly, manual | gitleaks secret detection → Dependency Review (PRs; non-blocking until the repository Dependency graph setting is enabled) → OSV-Scanner (scheduled/PR) |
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
- **gitleaks** scans full history (`fetch-depth: 0`) and uses `.gitleaks.toml`
  to allowlist placeholder templates.

## Artifacts

| Artifact | Produced by | Contents |
|---|---|---|
| `netbridge-debug-apk` | Build & Test | Debug APK |
| `android-test-reports` | Build & Test | Kotlin test HTML/XML + lint HTML |
| `native-test-results` | Native C++17 | JUnit XML for native tests |

## Repository settings to enable (manual, one-time)

These require repository-admin permission and cannot be created from files:

1. **Settings → Code security:** enable *Dependency graph* (required by the
   Dependency Review job — until enabled it reports `Forbidden` and is
   non-blocking), *Secret scanning*, *Push protection*, *Dependabot alerts*,
   *Dependabot security updates*, and *Code scanning* (default setup OFF — the
   CodeQL workflow provides advanced setup).
2. **Settings → Branches:** protect `main`; require the checks
   `Android build & Kotlin tests`, `CMake configure, C++17 tests & clang-tidy`,
   `Formatting (Spotless + clang-format)`, `Workflows, YAML & shell scripts`,
   `Secret detection (gitleaks)`, and CodeQL results before merge.
3. **Labels** (see `documentation/development/labels.md` or create during
   triage): `bug`, `enhancement`, `security`, `android`, `native`, `ci`,
   `documentation`, `dependencies`, `good first issue`.

The setup report (`docs/SETUP-REPORT.md`) records which of these were verified
during the initial environment setup.
