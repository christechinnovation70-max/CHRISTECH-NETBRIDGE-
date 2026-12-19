# Toolchain — pinned versions and rationale

Every version is pinned in **one place per ecosystem**:

- Gradle/Android: `gradle/libs.versions.toml`
- Gradle wrapper: `gradle/wrapper/gradle-wrapper.properties` (distribution + SHA-256)
- Native: `native/CMakeLists.txt` (GoogleTest URL + SHA-256), `.clang-format`, `.clang-tidy`
- Workflows: `.github/workflows/*.yml` (JDK, action commit SHAs, clang-format 18)

## Core pins

| Component | Version | Why this exact version |
|---|---|---|
| **JDK** | 17 (Temurin) | Minimum and default JDK for AGP 9.3 (per AGP 9.3 compatibility table: JDK 17 minimum/default). Also the JVM bytecode target for Kotlin/Java sources (`JavaVersion.VERSION_17`, `JvmTarget.JVM_17`). |
| **Gradle Wrapper** | 9.7.1 | AGP 9.3 requires Gradle ≥ 9.5.0. Kotlin Gradle Plugin 2.4.21 officially supports Gradle up to the 9.7 line; 9.7.1 is the latest patch on that line. Distribution SHA-256 is pinned (`acd53f1e…`). |
| **Android Gradle Plugin** | 9.3.3 | Latest patch of the AGP 9.3 line; includes the D8/R8 bug fixes of 9.3.3. Tested with compileSdk 37, Build Tools 36.0.0, JDK 17, Gradle 9.5+. |
| **Kotlin (KGP)** | 2.4.21 | KGP 2.4.x officially supports Gradle up to 9.7.x and AGP up to 9.3.x (Kotlin docs compatibility table). **Kotlin 2.5.0 is deliberately avoided:** the current GitHub CodeQL bundle cannot read Kotlin ≥ 2.4.30 metadata, which silently drops Kotlin from CodeQL coverage. |
| **AGP built-in Kotlin** | on by default | AGP 9 compiles Kotlin itself; the `org.jetbrains.kotlin.android` plugin is incompatible and intentionally absent. KGP is aligned by declaring `org.jetbrains.kotlin.jvm` (apply false) in the root build. |
| **compileSdk / targetSdk** | 37 | Maximum API level supported by AGP 9.3; matches current AndroidX releases. |
| **minSdk** | 24 (Android 7.0) | Broad device reach including older, low-end phones; all APIs used are available from API 24. |
| **Build Tools** | 36.0.0 (AGP default) | AGP default; present on GitHub-hosted runners. Not overridden. |
| **Android NDK** | 27.3.13750724 (r27c) | Preinstalled on `ubuntu-24.04` GitHub runners (the runner's default NDK), so CI does not download ~600 MB per run. r27 is an LTS-style mainline release compatible with AGP 9. |
| **CMake (Android SDK)** | 3.31.5 | Preinstalled Android SDK CMake package on `ubuntu-24.04` runners (also 4.1.2 available; 3.31.5 avoids CMake 4.x policy changes). Host CI uses cmake 3.31.6. |
| **C++ standard** | C++17 | Project requirement; enforced in `native/CMakeLists.txt` (`CXX_STANDARD 17`, extensions off) and in Gradle CMake flags. |
| **Ninja** | 1.13.2 (runner) | Preinstalled; used by both Gradle externalNativeBuild and host native builds. |
| **GoogleTest** | 1.18.0 | Current stable release; fetched by CMake `FetchContent` from codeload with pinned SHA-256 `6e3191c1…`. |
| **JUnit** | 4.13.2 | Standard JVM unit-test framework, zero transitive burden. |
| **AndroidX Core KTX** | 1.17.0 | Stable, requires compileSdk ≤ 36 and keeps the dependency surface minimal for low-end devices. |
| **Spotless / ktlint** | 8.12.0 / 1.8.0 | Current stable; Spotless uses ktlint 1.8.0 for Kotlin and Kotlin-Gradle formatting with `.editorconfig`. |
| **clang-format** | 18 | Preinstalled on GitHub `ubuntu-24.04` runners (`/usr/bin/clang-format-18`). Used for both format and check. |
| **clang-tidy** | 18 | Preinstalled on runners (`/usr/bin/clang-tidy-18`); configuration in `.clang-tidy`. |
| **actionlint** | 1.7.12 (SHA-256 pinned) | Workflow static analysis in the Quality job. |
| **shellcheck / yamllint** | runner-provided / 1.38.0 | Script and YAML linting. |

## Why not the absolute newest of everything?

- **Kotlin 2.5.0** would sideline CodeQL analysis of all Kotlin code.
- **AGP 9.5.x** requires Gradle ≥ 9.6 and is newer than the range officially
  supported by Kotlin 2.4.21. Staying on AGP 9.3.3 + Gradle 9.7.1 keeps every
  component inside its mutually documented compatibility window.
- **Gradle 9.8+** is outside KGP 2.4.21's officially supported range (max 9.7.x).
- **NDK r29/r30** are present on runners but are newer than needed and would
  change ABI/toolchain behaviour; r27c is the runner default and fully supported.

## AndroidX policy for low-end devices

Only shrink the dependency graph. Prefer platform APIs (e.g. `VpnService` is in
the Android framework). Do not add Compose, Room, Hilt or other large libraries
until the roadmap requires them; when adding an AndroidX artifact, add it to
`gradle/libs.versions.toml` with a comment explaining the need.

## Updating versions

1. Edit `gradle/libs.versions.toml` (or the relevant file).
2. Open a PR; Dependabot may also open grouped PRs weekly.
3. Check AGP/Kotlin/Gradle compatibility tables before merging.
4. Update this document in the same PR.
