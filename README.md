# CHRISTECH NETBRIDGE

Secure, lightweight device-to-device connectivity for Android — built and
maintained from a smartphone using **GitHub** and **Arena AI**, with all heavy
compilation performed by **GitHub Actions**.

> **Current state:** this repository contains the complete development
> environment (build toolchain, module skeleton, native C++17 foundation,
> CI/CD, security automation and documentation). The NETBRIDGE application
> itself has **not** started yet — see the [roadmap](documentation/development/roadmap.md).

---

## What is in this repository

| Layer | Location | Purpose |
|---|---|---|
| Android apps & libraries (Kotlin) | `android/` | `app`, `gateway`, `receiver`, `vpn-service` |
| Native C++17 networking | `native/` | `common`, `networking`, `transport`, `tunnel`, `jni` |
| Cloud services (future) | `cloud/` | `authentication`, `coordination`, `relay` |
| Backend (future) | `backend/` | `api`, `database` |
| Security policies & threat model | `security/`, `documentation/security/` | Secure defaults |
| Tests | `tests/`, `native/*/tests/`, `android/*/src/test/` | Unit, integration, security |
| Documentation | `documentation/` | Architecture, networking, security, development |
| Automation | `.github/workflows/` | Build, native, quality, security, CodeQL |
| Utilities | `scripts/` | Formatting, native tests, environment check |

## Toolchain (pinned)

| Tool | Version | Where it is pinned |
|---|---|---|
| JDK | **17** (Temurin) | `.github/workflows/*.yml`, `build.gradle.kts` |
| Gradle Wrapper | **9.4.1** (SHA-256 verified) | `gradle/wrapper/gradle-wrapper.properties` |
| Android Gradle Plugin | **9.2.1** | `gradle/libs.versions.toml` |
| Kotlin (KGP) | **2.4.21** | `gradle/libs.versions.toml` |
| compileSdk / targetSdk | **37** | `gradle/libs.versions.toml` |
| minSdk | **24** (Android 7.0) | `gradle/libs.versions.toml` |
| Android NDK | **r27c (27.3.13750724)** | `gradle/libs.versions.toml` |
| CMake (Android SDK) | **3.31.5** | `gradle/libs.versions.toml` |
| C++ standard | **C++17** | `native/CMakeLists.txt` |
| GoogleTest | **1.18.0** (SHA-256 pinned) | `native/CMakeLists.txt` |
| Spotless / ktlint | **8.12.0 / 1.8.0** | `gradle/libs.versions.toml` |
| clang-format / clang-tidy | **18** | `.clang-format`, `.clang-tidy`, workflows |
| AndroidX Core KTX | **1.17.0** | `gradle/libs.versions.toml` |
| JUnit | **4.13.2** | `gradle/libs.versions.toml` |

Every version choice and its rationale is documented in
[documentation/development/toolchain.md](documentation/development/toolchain.md).

## Quick start (phone-only workflow)

You never need Android Studio or a local SDK. Edit files in the GitHub web/mobile UI
(or with Arena AI) on a feature branch; GitHub Actions compiles and tests everything.

```bash
# Validate the Gradle wrapper
./gradlew --version

# Android: build the debug APK (Kotlin + C++17 for armeabi-v7a/arm64-v8a)
./gradlew :android:app:assembleDebug

# Android: run all Kotlin unit tests
./gradlew :android:app:testDebugUnitTest :android:gateway:testDebugUnitTest \
          :android:receiver:testDebugUnitTest :android:vpn-service:testDebugUnitTest

# Native: build & run the C++17 unit tests with sanitizers
./scripts/run-native-tests.sh --sanitizers

# Formatting
./scripts/format.sh          # apply
./scripts/check-format.sh    # verify (used in CI)
```

Full instructions, including how to work **entirely from an Android phone**,
are in [DEVELOPMENT.md](DEVELOPMENT.md).

## Architecture at a glance

```
Android device
  app (UI / orchestration)
   ├── gateway       — exposes this device as an authorised gateway
   ├── receiver      — accepts authorised peer connections
   └── vpn-service   — Android VpnService + JNI bridge ──► native/
                                                        ├── common
                                                        ├── networking (endpoints, framing, backoff)
                                                        ├── transport  (TLS/Noise-ready layer)
                                                        └── tunnel     (session state)

Cloud (future): authentication · coordination · relay
Backend (future): api · database
```

See [documentation/architecture/overview.md](documentation/architecture/overview.md).

## Compliance and security posture

- CHRISTECH NETBRIDGE does **not** bypass MTN Zambia billing, access controls or
  network restrictions. Any zero-rated or sponsored connectivity must be backed
  by an authorised operator agreement or a documented access mechanism.
- No secrets are ever committed; see [SECURITY.md](SECURITY.md) and `.env.example`.
- All peer connections must be explicitly authorised by the device owner.
- Established, audited protocols and libraries are used where practical; custom
  cryptography is never invented.

## Repository layout

```
CHRISTECH-NETBRIDGE-/
├── .github/                 workflows, dependabot, issue/PR templates, labels
├── .githooks/               optional local git hooks
├── android/                 Android/Gradle multi-module project
│   ├── app/
│   ├── gateway/
│   ├── receiver/
│   └── vpn-service/
├── native/                  C++17 NDK/CMake project
│   ├── common/  networking/  transport/  tunnel/  jni/  tests/
├── cloud/                   authentication/ coordination/ relay/ (future)
├── backend/                 api/ database/ (future)
├── security/                security policies and checklists
├── tests/                   unit/ integration/ security/ (cross-cutting)
├── documentation/           architecture/ networking/ security/ development/
├── scripts/                 format, check-format, run-native-tests, verify-environment
├── gradle/libs.versions.toml
├── gradle.properties
├── settings.gradle.kts
├── build.gradle.kts
├── DEVELOPMENT.md           phone-first workflow guide
├── CONTRIBUTING.md
├── SECURITY.md
├── LICENSE                  Apache-2.0
└── .gitignore
```

## Documentation index

- [DEVELOPMENT.md](DEVELOPMENT.md) — working entirely through GitHub + Arena AI
- [documentation/development/toolchain.md](documentation/development/toolchain.md)
- [documentation/development/build-and-test.md](documentation/development/build-and-test.md)
- [documentation/development/ci-cd.md](documentation/development/ci-cd.md)
- [documentation/development/troubleshooting.md](documentation/development/troubleshooting.md)
- [documentation/development/roadmap.md](documentation/development/roadmap.md)
- [documentation/development/dependencies.md](documentation/development/dependencies.md)
- [documentation/architecture/overview.md](documentation/architecture/overview.md)
- [documentation/architecture/repository-structure.md](documentation/architecture/repository-structure.md)
- [documentation/networking/foundation.md](documentation/networking/foundation.md)
- [documentation/security/threat-model.md](documentation/security/threat-model.md)
- [documentation/security/secure-coding-guidelines.md](documentation/security/secure-coding-guidelines.md)
- [CONTRIBUTING.md](CONTRIBUTING.md) · [SECURITY.md](SECURITY.md)
- [docs/SETUP-REPORT.md](docs/SETUP-REPORT.md) — environment setup report
