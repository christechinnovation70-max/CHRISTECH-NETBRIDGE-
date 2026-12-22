# Build and test instructions

All commands run from the repository root. On GitHub Actions the toolchain is
preinstalled; locally you need only what is listed per section.

## Android / Kotlin (requires JDK 17 + Android SDK/NDK on CI)

```bash
# Build the debug APK (compiles Kotlin and the C++17 native library for armeabi-v7a + arm64-v8a)
./gradlew :android:app:assembleDebug

# Build the host JNI library used by the JVM unit tests (needs a JDK for jni.h)
./scripts/build-host-jni.sh

# Run all Kotlin unit tests (includes real JNI calls into libnetbridge.so)
./gradlew :android:app:testDebugUnitTest \
          :android:gateway:testDebugUnitTest \
          :android:receiver:testDebugUnitTest \
          :android:vpn-service:testDebugUnitTest

# Android lint
./gradlew :android:app:lintDebug :android:vpn-service:lintDebug \
          :android:gateway:lintDebug :android:receiver:lintDebug

# Formatting
./gradlew spotlessApply   # apply
./gradlew spotlessCheck   # verify (CI)
```

The APK is written to `android/app/build/outputs/apk/debug/`. Each workflow run
also uploads it as the `netbridge-debug-apk` artifact.

## Native C++17 (works in CI **and** the Arena sandbox)

Requirements: `cmake` ≥ 3.22, `ninja`, a C++17 compiler, and network access to
fetch GoogleTest (only when `NETBRIDGE_BUILD_TESTS=ON`).

```bash
./scripts/run-native-tests.sh             # build + run native tests
./scripts/run-native-tests.sh --sanitizers  # with ASan + UBSan
./scripts/run-native-tests.sh --clean     # wipe build dir first
```

Equivalent manual steps:

```bash
cmake -S native -B native/build/host-tests -G Ninja \
      -DCMAKE_BUILD_TYPE=Debug -DNETBRIDGE_BUILD_TESTS=ON
cmake --build native/build/host-tests
ctest --test-dir native/build/host-tests --output-on-failure
```

### Static analysis (clang-tidy 18)

```bash
cmake -S native -B native/build/tidy -G Ninja -DNETBRIDGE_BUILD_TESTS=OFF
files=$(git ls-files 'native/*/src/*.cpp' 'native/*/include/*.h' 'native/*/include/*/*/*.h')
clang-tidy-18 -p native/build/tidy $files
```

### Formatting (clang-format 18)

```bash
./scripts/format.sh                     # apply (also runs Spotless if java is present)
CLANG_FORMAT=clang-format-18 FORMAT_NATIVE_ONLY=1 ./scripts/check-format.sh
```

## Cross-cutting test layout

- `native/*/tests/` — GoogleTest unit tests (compiled by CMake, run via ctest).
- `android/*/src/test/` — JUnit 4 Kotlin unit tests. `BridgeEngineTest` calls
  the real JNI functions; the host library comes from `scripts/build-host-jni.sh`
  (`native/build/host-jni`, added to `java.library.path` by the root build).
- `tests/unit/`, `tests/integration/`, `tests/security/` — placeholders for
  cross-module tests (see `tests/README.md`).

## Build reports

- Kotlin: `android/*/build/reports/tests/testDebugUnitTest/index.html` and
  `android/*/build/test-results/testDebugUnitTest/*.xml` (uploaded as artifacts).
- Native: `native/build/host-tests/native-test-results.xml` (JUnit XML).
- Android lint: `android/*/build/reports/lint-results-*.html` (uploaded).

## Verifying the environment

```bash
./scripts/verify-environment.sh
```

Prints installed tool versions and checks the pinned values in the catalog and
wrapper properties for consistency.
