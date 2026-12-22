# Repository structure

```
.
├── .editorconfig                 whitespace + ktlint settings
├── .clang-format                 C++ formatting (clang-format 18)
├── .clang-tidy                   C++ static analysis rules
├── .gitleaks.toml                secret detection config
├── .yamllint.yml                 YAML lint config
├── .env.example / .env.sample    placeholder environment templates
├── .githooks/pre-commit          optional local guards
├── .github/
│   ├── workflows/
│   │   ├── build.yml             Android/Kotlin build + tests + lint
│   │   ├── native.yml            CMake + C++17 tests (ASan/UBSan) + clang-tidy + format
│   │   ├── quality.yml           Spotless, clang-format, actionlint, yamllint, shellcheck
│   │   ├── security.yml          gitleaks, dependency review, OSV-Scanner
│   │   └── codeql.yml            CodeQL java-kotlin + c-cpp
│   ├── dependabot.yml            grouped weekly updates
│   ├── labeler.yml               path-based label rules
│   ├── actionlint.yaml           runner label declarations
│   └── ISSUE_TEMPLATE/           issue forms + PR template
├── android/
│   ├── app/                      application module (com.christech.netbridge)
│   ├── gateway/                  library: gateway role
│   ├── receiver/                 library: receiver role
│   └── vpn-service/              library: VpnService + native integration
├── native/
│   ├── CMakeLists.txt            host + Android build entry point
│   ├── common/  networking/  transport/  tunnel/
│   ├── jni/                      JNI shared library (Android only)
│   └── tests/                    CMake test target definitions
├── cmake/
│   ├── CompilerWarnings.cmake
│   └── Sanitizers.cmake
├── cloud/
│   ├── authentication/  coordination/  relay/   (future services; README only)
├── backend/
│   ├── api/  database/                          (future backend; README only)
├── security/                     security checklists and policies
├── tests/
│   ├── unit/  integration/  security/           cross-module test placeholders
├── documentation/
│   ├── architecture/  networking/  security/  development/
├── scripts/
│   ├── format.sh                 clang-format + Spotless
│   ├── check-format.sh           CI format verification
│   ├── run-native-tests.sh       CMake + ctest (optional sanitizers)
│   ├── build-host-jni.sh         host build of libnetbridge.so for JVM unit tests
│   ├── build-android.sh          full Android validation chain
│   └── verify-environment.sh     tool versions + pin consistency
├── docs/SETUP-REPORT.md          environment setup report
├── docs/VALIDATION.md            latest validation results
├── gradle/libs.versions.toml     version catalog (single source of truth)
├── gradle/wrapper/               Gradle 9.4.1 wrapper (SHA-256 pinned)
├── gradle.properties             Gradle/RAM settings
├── settings.gradle.kts           module includes + repositories
├── build.gradle.kts              root plugins + Spotless configuration
├── gradlew / gradlew.bat         wrapper launchers
├── DEVELOPMENT.md                phone-first workflow guide
├── CONTRIBUTING.md
├── SECURITY.md
├── LICENSE                       Apache-2.0
└── README.md
```

## Rules for adding files

- Keep module boundaries: Android code under `android/<module>/`, native under
  `native/<component>/`.
- Empty directories are not tracked by Git; each future-service directory has a
  `README.md` explaining its intended contents.
- Generated output (`build/`, `.gradle/`, `.cxx/`, `native/build/`) is ignored.
- Never commit secrets or `.env` files.
