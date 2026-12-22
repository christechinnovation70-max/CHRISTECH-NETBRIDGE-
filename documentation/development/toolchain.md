# Toolchain — pinned versions and rationale

Every version is pinned in **one place per ecosystem**:

- Gradle/Android: `gradle/libs.versions.toml`
- Gradle wrapper: `gradle/wrapper/gradle-wrapper.properties` (distribution + SHA-256)
- Native: `native/CMakeLists.txt` (GoogleTest URL + SHA-256), `.clang-format`, `.clang-tidy`
- Workflows: `.github/workflows/*.yml` (JDK, action commit SHAs, clang-format 18)

## Core pins

| Component | Version | Why this exact version |
|---|---|---|
| **JDK** | 17 (Temurin) | Minimum and default JDK for AGP 9.2 (per the AGP compatibility table: JDK 17 minimum/default). Also the JVM bytecode target for Kotlin/Java sources (`JavaVersion.VERSION_17`, `JvmTarget.JVM_17`). |
| **Gradle Wrapper** | 9.4.1 | AGP 9.2.1 requires Gradle ≥ 9.4.1 (its default is 9.4.1). KGP 2.4.20–2.4.21 officially supports Gradle 7.6.3–9.7.0, so 9.4.1 is inside the matrix. Distribution SHA-256 is pinned (`2ab2958f…`); the wrapper jar is the official Gradle 9.4.1 wrapper. |
| **Android Gradle Plugin** | 9.2.1 | Highest AGP patch that is inside KGP 2.4.21's officially supported AGP range (8.5.2–9.3.1) *and* free of the AGP 9.3.0/9.3.1 lint crash on JDK 17 (Google issue 522845800 — `NoSuchMethodError: java.util.List.removeLast()` in the bundled IntelliJ parser, fixed only in AGP 9.3.2, which is above KGP 2.4.21's supported maximum). Supports compileSdk 37; minimum/default Gradle 9.4.1. |
| **Kotlin (KGP)** | 2.4.21 | Compatibility matrix (Kotlin docs): KGP 2.4.20–2.4.21 supports Gradle 7.6.3–9.7.0 and AGP 8.5.2–9.3.1. **Kotlin 2.5.0 is deliberately avoided:** CodeQL bundle 2.27.7 (shipped by `codeql-action` v4.39.7) cannot analyse Kotlin ≥ 2.4.30 metadata, which would drop Kotlin from CodeQL coverage. |
| **AGP built-in Kotlin** | on by default | AGP 9 compiles Kotlin itself; the `org.jetbrains.kotlin.android` plugin is incompatible and intentionally absent. KGP is aligned by declaring `org.jetbrains.kotlin.jvm` (apply false) in the root build. |
| **compileSdk / targetSdk** | 37 | Maximum API level supported by AGP 9.2; matches current AndroidX releases. |
| **minSdk** | 24 (Android 7.0) | Broad device reach including older, low-end phones; all APIs used are available from API 24. |
| **Build Tools** | 36.0.0 (AGP default) | AGP default; present on GitHub-hosted runners. Not overridden. |
| **Android NDK** | 27.3.13750724 (r27c) | Preinstalled on `ubuntu-24.04` GitHub runners, so CI does not download ~600 MB per run. r27 is compatible with AGP 9.x; the AGP default (r28.2) is not preinstalled on the runner image. |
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

## Compatibility matrix (source of truth)

Kotlin Gradle Plugin compatibility table (kotlinlang.org, "Configure a Gradle
project") for the pinned KGP **2.4.21**:

| KGP | Gradle min–max | AGP min–max |
|---|---|---|
| 2.5.0 | 8.14–9.8.1 | 8.8.2–9.4.1 |
| **2.4.20–2.4.21** | **7.6.3–9.7.0** | **8.5.2–9.3.1** |
| 2.4.0–2.4.10 | 7.6.3–9.5.0 | 8.5.2–9.1.0 |

AGP compatibility (developer.android.com release notes):

| AGP | Min/default Gradle | Build Tools | JDK | Max API |
|---|---|---|---|---|
| 9.5.x | 9.6.0 | 36.0.0 | 17 | 37 |
| 9.3.x | 9.5.0 | 36.0.0 | 17 | 37 |
| **9.2.x** | **9.4.1** | **36.0.0** | **17** | **37** |

Chosen combination: **KGP 2.4.21 + AGP 9.2.1 + Gradle 9.4.1**. Every pair in
that triple is inside the officially published supported range:
Gradle 9.4.1 ∈ [7.6.3, 9.7.0] and AGP 9.2.1 ∈ [8.5.2, 9.3.1].

## Why not the absolute newest of everything?

- **Kotlin 2.5.0** would sideline CodeQL analysis of all Kotlin code
  (CodeQL 2.27.7 supports Kotlin < 2.4.30; support for 2.5.0 was rolled back
  upstream in github/codeql#23167).
- **AGP 9.3.0 / 9.3.1** crash Android lint on JDK 17 (Google issue 522845800,
  fixed in 9.3.2). **AGP 9.3.2+ / 9.4.x / 9.5.x** are newer than the AGP maximum
  officially supported by KGP 2.4.21 (9.3.1). With Kotlin 2.4.21 pinned for
  CodeQL, AGP 9.2.1 is the highest AGP line that satisfies both constraints.
- **Gradle 9.4.2+ / 9.5+** are newer than AGP 9.2.1's default line and closer
  to the top of KGP 2.4.21's supported Gradle range (9.7.0); 9.4.1 is the exact
  minimum/default Gradle version for AGP 9.2.1 and inside the KGP range.
- **NDK r29/r30** are present on runners but are newer than needed and would
  change ABI/toolchain behaviour; r27c is the runner default and fully supported.

When CodeQL adds Kotlin 2.5.0 support, the upgrade path is
Kotlin 2.5.0 + AGP 9.4.1 + Gradle 9.8.1 (top of the KGP 2.5.0 supported range).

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
