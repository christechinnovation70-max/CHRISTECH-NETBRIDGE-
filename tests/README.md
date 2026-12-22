# Tests

| Type | Location | Runner |
|---|---|---|
| Native unit | `native/*/tests/` (GoogleTest) | `scripts/run-native-tests.sh` / Native C++17 workflow |
| Android unit | `android/*/src/test/` (JUnit 4) | `./gradlew ...testDebugUnitTest` / Build & Test workflow |
| Cross-module unit | `tests/unit/` | TBD with first cross-module feature |
| Integration | `tests/integration/` | TBD |
| Security | `tests/security/` | TBD |

Test naming: `<ClassOrFeature>Test.kt` / `<feature>_test.cpp`.
Every bug fix should add a regression test at the lowest practical level.
