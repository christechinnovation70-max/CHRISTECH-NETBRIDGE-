# Developing CHRISTECH NETBRIDGE from an Android phone

This project is designed so that a developer can build, test and ship quality
changes **without a desktop computer, Android Studio, a local Android SDK, or a
powerful phone**. All compilation happens on GitHub-hosted runners; your phone
only needs a browser (or the GitHub app) and optionally Arena AI.

---

## 1. The mental model

```
Your phone / Arena AI  ──edit files──►  GitHub repository (feature branch)
                                              │  push / pull request
                                              ▼
                              GitHub Actions (ubuntu-24.04 runners)
                              ├── Build & Test      (APK + Kotlin tests)
                              ├── Native C++17      (CMake + GoogleTest + clang-tidy)
                              ├── Quality           (Spotless + clang-format + actionlint + yamllint + shellcheck)
                              ├── Security          (gitleaks + dependency review + OSV)
                              └── CodeQL            (java-kotlin + c-cpp)
                                              │
                                              ▼
                              Artifacts: debug APK, test reports, SARIF results
```

Your phone never compiles anything. It never downloads the Android SDK.
Nothing of the heavy toolchain lives on the device.

## 2. Daily workflow

1. **Open an issue** (optional but recommended) describing the change.
2. **Create / use a branch.** Arena AI works on the branch for your session;
   for manual work, create one in the GitHub UI.
3. **Edit files** — GitHub web editor, GitHub mobile app, or ask Arena AI.
4. **Push / open a pull request.** Every workflow runs automatically on the PR.
5. **Read the checks.** If something fails, open the failing job — error
   messages are surfaced as annotations so the summary on the PR shows the exact
   compiler/Gradle message.
6. **Use the debug APK artifact** from the *Build & Test* workflow to install
   the app on your phone (`Actions → run → Artifacts → netbridge-debug-apk`).
   Downloading an artifact and installing an APK both work from a phone browser.
7. **Merge** when all required checks are green.

## 3. Working with Arena AI

Arena AI can create, modify and organise files, run the lightweight checks that
work in its sandbox (C++ build & tests, clang-format, shell/YAML lint) and read
GitHub Actions results for the heavier Android builds. Effective prompts:

- "Add a Kotlin class `PairingManager` in `android/gateway` with a unit test."
- "Refactor `native/networking/src/frame_codec.cpp` and run `scripts/run-native-tests.sh`."
- "Open a PR for this branch and inspect the failing workflow job."
- "Update the pinned versions in `gradle/libs.versions.toml` and explain each change."

Tips:

- Keep each request focused on one module or concern.
- Ask for tests to be added alongside behaviour.
- Ask Arena to push and then **verify CI** rather than assuming it passed.

## 4. What runs where

| Check | Where it runs | Typical time |
|---|---|---|
| C++17 build + unit tests | Arena sandbox **and** GitHub Actions | seconds |
| clang-format check | Arena sandbox **and** GitHub Actions | seconds |
| Android APK build (Kotlin + NDK/CMake) | **GitHub Actions only** (needs Android SDK/NDK) | ~2–4 min |
| Kotlin unit tests | **GitHub Actions only** | ~1–2 min |
| Android lint | **GitHub Actions only** | ~1 min |
| CodeQL, OSV, gitleaks, Dependency Review | **GitHub Actions only** | varies |

Arena's sandbox has no JDK or Android SDK in this environment by design; never
claim an Android build passed unless the GitHub Actions run for that commit is
green.

## 5. Low-bandwidth / low-storage tips

- Prefer the GitHub **mobile web** or app over downloading the repo.
- The Android build uses GitHub's Gradle cache (`gradle/actions/setup-gradle`);
  you do not manage any caches on the phone.
- The debug APK is uploadable as an artifact; only download it when you need
  to test on-device.
- All workflows use `concurrency` groups so obsolete runs cancel automatically.
- Do not enable local emulators on the phone; use unit tests and, later,
  on-device manual testing.

## 6. Adding a new module

- **Android library**: copy `android/receiver/` to `android/<name>/`, adjust
  `namespace`, add it to `settings.gradle.kts` next to the other `include(...)`
  lines, and add it to `android/app/build.gradle.kts` dependencies if the app
  uses it.
- **Native library**: create `native/<name>/CMakeLists.txt` (copy from
  `native/receiver`-equivalent, e.g. `native/tunnel/`), add
  `add_subdirectory(<name>)` to `native/CMakeLists.txt`, and add a test target in
  `native/tests/CMakeLists.txt`.

## 7. Quality gates before you merge

A pull request is mergeable when all of these are green:

1. **Build & Test** — APK built, Kotlin tests pass, Android lint passes.
2. **Native C++17** — CMake configure, ASan/UBSan tests, clang-tidy, format.
3. **Quality** — Spotless, clang-format, actionlint, yamllint, shellcheck.
4. **Security** — gitleaks, Dependency Review, OSV.
5. **CodeQL** — no new alerts.

If GitHub branch protection is available for this repository, mark these checks
as required. See [documentation/development/ci-cd.md](documentation/development/ci-cd.md).

## 8. Fixing common failures quickly

| Symptom in CI | Likely cause | Fix |
|---|---|---|
| `spotlessCheck` fails | Kotlin formatting | In your branch, run `./gradlew spotlessApply` (Arena can run it if JDK exists; otherwise wait for CI or format manually — ktlint rules are in `.editorconfig`) |
| `clang-format` fails | C++ formatting | Ask Arena to run `scripts/format.sh` |
| `clang-tidy` reports findings | Warning in native code | Fix the finding; check `.clang-tidy` for the active checks |
| Gradle plugin resolution error | Network/temporary | Re-run the job; see `documentation/development/troubleshooting.md` |
| actionlint error | Workflow YAML error | Read the file:line from the job log; the annotation quote the exact issue |

More in [documentation/development/troubleshooting.md](documentation/development/troubleshooting.md).
