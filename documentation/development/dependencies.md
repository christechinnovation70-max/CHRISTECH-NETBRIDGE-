# Dependency management

## Principles

1. **One pin location per ecosystem.**
   - Gradle/Android: `gradle/libs.versions.toml` (Gradle version catalog).
   - Native: `native/CMakeLists.txt` (FetchContent URL + SHA-256) and toolchain
     files (`.clang-format`, `.clang-tidy`).
   - CI tools: workflow files (action SHAs, pinned lint tools).
2. **Minimalism for low-end devices.** No dependency is added unless a concrete
   feature needs it. Platform APIs (`VpnService`, `java.net`, etc.) come first.
3. **Reproducibility.** No dynamic versions (`+`, `latest.release`, snapshots).
   Every artifact is a fixed version; GoogleTest is additionally hash-pinned.
4. **Supply chain.** GitHub Actions are pinned to full commit SHAs; the Gradle
   wrapper is SHA-256 pinned and validated in CI; gitleaks/OSV/Dependency
   Review run automatically.

## Adding a dependency

1. Add the version and library to `gradle/libs.versions.toml` with a short
   comment explaining why it is needed (and its size/size impact if relevant).
2. Reference it as `libs.<alias>` in the module's `build.gradle.kts`.
3. Open a PR. Dependency Review, OSV-Scanner and (for PRs touching the catalog)
   Dependabot will evaluate it.
4. Update `documentation/development/toolchain.md` if it is a build tool.

## Updating versions

- Dependabot opens grouped weekly PRs (Gradle toolchain, Gradle libraries,
  GitHub Actions, pip). Review the changelog and compatibility notes (especially
  AGP ↔ Gradle ↔ Kotlin), then merge.
- Manual bumps follow the same review. Always check:
  - AGP 9.x compatibility table (Gradle minimum, JDK, max API level, NDK default)
  - Kotlin Gradle Plugin compatibility table (Gradle & AGP ranges)
  - GitHub runner image contents (`actions/runner-images` Ubuntu 24.04 readme)
  - CodeQL supported Kotlin metadata versions (currently Kotlin < 2.4.30)
- After merging a version change, the `Build & Test` and `Native C++17` jobs
  must be green before any release branch is cut.

## Removing a dependency

Remove it from the catalog and all `build.gradle.kts` references in one PR.
Confirm no `build/` or cached artifact is required. Keep the PR small.

## License and vulnerability review

- Prefer Apache-2.0/MIT/BSD-compatible licences; avoid GPL/LGPL in Android
  runtime components unless a documented exception exists.
- All advisories are surfaced by OSV-Scanner / Dependency Review / Dependabot;
  high and critical findings block merges.
