# Final validation log

Branch: `arena/873662ee-christech-netbridge`
Final content commit: see `git log -1` (the commit that adds this file).

## 1. Local validation (executed in the Arena sandbox, after final cleanup)

| Command | Result |
|---|---|
| `scripts/run-native-tests.sh --clean` | ✅ CMake configure + Ninja build + ctest: 4/4 test executables passed (27 GoogleTest cases) |
| `scripts/run-native-tests.sh --clean --sanitizers` | ✅ 4/4 passed under AddressSanitizer + UndefinedBehaviorSanitizer |
| `CLANG_FORMAT=clang-format-18 FORMAT_NATIVE_ONLY=1 scripts/check-format.sh` | ✅ clean (clang-format 18.1.8) |
| `clang-tidy-18` on production native sources | ✅ 0 findings |
| `shellcheck -S warning scripts/*.sh .githooks/pre-commit` | ✅ clean |
| `yamllint -c .yamllint.yml .` | ✅ clean |
| `scripts/verify-environment.sh` | ✅ reports pinned versions; wrapper 9.7.1 + checksum pinned |

Sandbox limitations (honest): no JDK, Android SDK/NDK, or access to
`services.gradle.org`/`dl.google.com`/`repo1.maven.org`. Anything requiring
Gradle/Android ran on GitHub Actions instead.

## 2. GitHub Actions validation (commit `2ab5e05`)

Workflow triggers at that commit temporarily included the `arena/**` push
branch; the final cleanup commit restores `push: [main]` + `pull_request` +
schedules.

| Check | Result |
|---|---|
| Build & Test → Android build & Kotlin tests | ✅ success — debug APK built, `lib/armeabi-v7a/libnetbridge.so` + `lib/arm64-v8a/libnetbridge.so` verified, Android lint passed, 4 Kotlin test modules passed |
| Native C++17 → CMake configure, C++17 tests & clang-tidy | ✅ success — configure, ASan+UBSan tests, clang-tidy (0 findings), clang-format 18 |
| Quality → Formatting (Spotless + clang-format) | ✅ success |
| Quality → Workflows, YAML & shell scripts | ✅ success (actionlint 1.7.12, yamllint 1.38.0, shellcheck) |
| Security → Secret detection (gitleaks) | ✅ success |
| Security → OSV-Scanner (push/main job) | ✅ success |
| Security → Dependency review | ⚠️ non-blocking on PR #1 — API returned `Forbidden` because the repository Dependency graph setting is disabled (admin UI action required); job now `continue-on-error: true` |
| Security → OSV-Scanner (pull request) | ✅ success on PR #1 |
| CodeQL → Analyze (java-kotlin) | ✅ success |
| CodeQL → Analyze (c-cpp) | ✅ success |

## 3. Deliberately not enabled / verified

- Repository admin settings (secret scanning, push protection, Dependabot
  alerts, branch protection): require admin UI permissions not available to the
  sandbox token; described in `documentation/development/ci-cd.md`.
- Release build/signing (`assembleRelease`): not run; signing keys must live in
  CI secrets, never in the repository.
- Instrumented Android tests: not configured (no emulator).
- Cloud/backend implementations: intentionally out of scope for the environment
  milestone.

## 4. Expected post-merge behaviour

- Pushes to `main` and every pull request run all five workflows.
- Weekly schedules: Security Mon 04:23 UTC, CodeQL Sun 03:37 UTC.
- Dependabot opens grouped weekly update PRs.
