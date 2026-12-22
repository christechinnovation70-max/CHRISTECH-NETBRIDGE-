# Troubleshooting

### `Plugin [id: 'org.jetbrains.kotlin.android'] ...` / built-in Kotlin errors
AGP 9 has built-in Kotlin. Never add `org.jetbrains.kotlin.android` or
`kotlin-android`. KGP is aligned by `alias(libs.plugins.kotlin.jvm) apply false`
in the root build file.

### `Plugin [id: 'org.jetbrains.kotlin.jvm'] was not found`
Transient plugin-portal/network hiccup during Gradle plugin resolution. Re-run
the job. If it persists, confirm `mavenCentral()` and `gradlePluginPortal()` are
present in `pluginManagement.repositories` in `settings.gradle.kts`.

### `Unresolved reference 'ndk'` in a library `build.gradle.kts`
In AGP 9 the `ndk { abiFilters ... }` block lives inside
`defaultConfig { ... }`, not at the top level of `android { }`.

### NDK / CMake toolchain errors
- Check `ndk = "27.3.13750724"` and `cmake = "3.31.5"` in
  `gradle/libs.versions.toml`.
- On GitHub runners both are preinstalled at
  `/usr/local/lib/android/sdk/ndk/27.3.13750724` and
  `/usr/local/lib/android/sdk/cmake/3.31.5`.
- Do not mix `c++_static` across multiple `.so` files; `vpn-service` uses
  `c++_shared` deliberately.

### Kotlin unit tests fail with `UnsatisfiedLinkError: no netbridge in java.library.path`
The JVM tests call the real JNI functions. Build the host library first:
`./scripts/build-host-jni.sh` (requires a JDK so that `jni.h` is available).
CI runs it automatically before `testDebugUnitTest`.

### `Could not find com.android.tools.build:gradle:9.2.1` or similar
Check the network/proxy; all versions are pinned in
`gradle/libs.versions.toml`. Do not "fix" resolution by changing versions.

### Native tests fail to fetch GoogleTest
`native/CMakeLists.txt` fetches GoogleTest from
`https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.18.0` with a
pinned SHA-256. If the sandbox/network cannot reach `codeload.github.com`,
build without tests (`-DNETBRIDGE_BUILD_TESTS=OFF`) or run tests in CI.

### `-Werror` failures on new native code
All native targets compile with warnings-as-errors (`cmake/CompilerWarnings.cmake`).
Fix the warning; do not disable the flag globally. For third-party code, wrap it
as `SYSTEM` includes rather than suppressing warnings project-wide.

### clang-tidy findings
Run locally:
```bash
cmake -S native -B native/build/tidy -G Ninja -DNETBRIDGE_BUILD_TESTS=OFF
clang-tidy-18 -p native/build/tidy $(git ls-files 'native/*/src/*.cpp' 'native/*/include/*.h' 'native/*/include/*/*/*.h')
```
Review `.clang-tidy`; only add a `-check` disable with a comment justifying it.

### Dependency review fails with `Forbidden` (HTTP 403)
The action calls `GET /repos/{owner}/{repo}/dependency-graph/compare/{base}...{head}`.
A 403 can mean the repository **Dependency graph** setting is off, a token
rate limit, or insufficient token permissions; it is not always a disabled
feature. The job's "Check Dependency graph access" step probes the same
endpoint first and prints the HTTP status plus GitHub's message. Enable
Dependency graph at `https://github.com/<owner>/<repo>/settings/security_analysis`
if it is off, then re-run the job. The check is **not** suppressed: a 403 fails
the PR until the access problem is resolved.

### Spotless fails on Kotlin formatting
Formatting rules come from `.editorconfig` + ktlint 1.8.0. In a full checkout:
`./gradlew spotlessApply`. In the Arena sandbox without a JDK, ask Arena to
push and inspect the Spotless diff printed in the Quality job, or edit to match
ktlint conventions (4 spaces, trailing commas allowed, max line 120, newline at
EOF).

### `gradlew` permission denied
`git update-index --chmod=+x gradlew` (on a machine with git) or run
`bash ./gradlew ...`.

### Gradle wrapper validation fails
The `gradle-wrapper.jar` must match Gradle's published checksums. The wrapper in
this repo was taken from the official Gradle 9.4.1 wrapper (`gradle/actions
wrapper-validation` verifies it on every run). Do not replace it manually.

### Android lint fails on a new API
Check `minSdk = 24`. Guard newer APIs with `@RequiresApi`/`Build.VERSION.SDK_INT`
checks, or raise `minSdk` only with an explicit architectural decision in
`documentation/architecture/overview.md`.

### Workflow syntax error from actionlint
The Quality job prints `file:line:column: message`. Common cases: wrong
indentation of `with:`, a missing `runs-on`, or a runner label not declared in
`.github/actionlint.yaml`.

### Artifact upload warning "No files were found"
Expected when a job fails before producing outputs; upload steps use
`if-no-files-found: ignore` except the APK upload in Build & Test.

### Secret scan passes but finds nothing (`[extends]` typo)
`gitleaks` expects the extension table to be named `[extend]`:

```toml
[extend]
useDefault = true
```

A `[extends] path = "default"` table is silently ignored — the scan runs with
zero rules and always reports "no leaks found". After changing `.gitleaks.toml`,
verify locally with `gitleaks detect -s . -c .gitleaks.toml --redact` and check
that the debug log contains `extending config with default config`.

### gitleaks flags a doc or workflow file
Fix the finding. Do not allowlist `documentation/**`, `.github/workflows/**` or
other broad paths in `.gitleaks.toml`; only the exact placeholder templates
`.env.example` and `.env.sample` are allowlisted. For a verified false positive
in a single line, prefer an inline `gitleaks:allow` comment on that line or a
fingerprint entry in `.gitleaksignore` over a path allowlist.
