# CI/CD workflows

All workflows use GitHub-hosted `ubuntu-24.04` runners, least-privilege
`permissions`, `concurrency` groups (obsolete runs cancel), and actions pinned
to full commit SHAs. They run on pull requests and relevant pushes.

| Workflow | File | Triggers | What it does |
|---|---|---|---|
| **Build & Test** | `.github/workflows/build.yml` | PRs, pushes to `main`, manual | Wrapper validation → JDK 17 → Gradle cache → `assembleDebug` (Kotlin + NDK/CMake for `armeabi-v7a`, `arm64-v8a`) → Android lint → host JNI build (`scripts/build-host-jni.sh`) → all Kotlin unit tests (including real JNI calls into `libnetbridge.so`) → uploads APK + reports |
| **Native C++17** | `.github/workflows/native.yml` | PRs, pushes to `main`, manual | CMake configure validation → build & run GoogleTest suite with ASan + UBSan → host JNI library build → clang-tidy 18 → clang-format check |
| **Quality** | `.github/workflows/quality.yml` | PRs, pushes to `main`, manual | Spotless (`spotlessCheck`) → clang-format → actionlint (pinned binary, checksum verified) → yamllint → shellcheck |
| **Security** | `.github/workflows/security.yml` | PRs, pushes to `main`, weekly, manual | gitleaks secret detection → Dependency graph access probe + Dependency Review (PRs, blocking) → OSV-Scanner (scheduled/PR) |
| **CodeQL** | `.github/workflows/codeql.yml` | PRs to `main`, pushes to `main`, weekly, manual | `java-kotlin` (manual Gradle build) + `c-cpp` (`build-mode: none`) |

## Workflow design notes

- **Build & Test** runs `assembleDebug` before lint and tests so Kotlin
  compilation errors surface first with `--stacktrace`.
- **Native tests** run under AddressSanitizer + UndefinedBehaviorSanitizer with
  `-fno-sanitize-recover=all`, so any memory/UB error fails the job.
- **clang-tidy** runs over production native sources only (tests and the JNI
  glue are compiled by the Android build). Findings in our own headers/sources
  fail the job.
- **CodeQL** must use `build-mode: manual` for `java-kotlin` because Kotlin
  requires a build; `build-mode: none` excludes Kotlin files.
- **gitleaks** scans full history (`fetch-depth: 0`) with the pinned version
  `8.30.1` (`GITLEAKS_VERSION`). `.gitleaks.toml` extends the built-in default
  ruleset (`[extend] useDefault = true`, no rules disabled) and allowlists only
  the exact paths `.env.example` and `.env.sample`. Documentation, workflow,
  build and source files are always scanned — do not add broad path allowlists.
  The extension table must be spelled `[extend]`; `[extends] path = "default"`
  is silently ignored by gitleaks and leaves the scan with zero rules.
- **Dependency review** has a preflight step that calls the same
  `dependency-graph/compare` endpoint with the job token and prints the HTTP
  status plus GitHub's message, because the action's own error text ("Forbidden")
  does not distinguish a disabled Dependency graph from a rate limit or token
  problem. The review itself is **not** wrapped in `continue-on-error`.
- **Build & Test** builds the host JNI library before the Kotlin unit tests so
  `BridgeEngineTest` exercises the real `nativeVersion()`/`nativeLibraryName()`
  JNI calls; `android/vpn-service` still packages the NDK-built
  `libnetbridge.so` for `armeabi-v7a` and `arm64-v8a`.

## Artifacts

| Artifact | Produced by | Contents |
|---|---|---|
| `netbridge-debug-apk` | Build & Test | Debug APK |
| `android-test-reports` | Build & Test | Kotlin test HTML/XML + lint HTML |
| `native-test-results` | Native C++17 | JUnit XML for native tests |

## Repository settings to enable (manual, one-time)

These require repository-admin permission and cannot be created from files.
Everything below is done in the GitHub web UI from the repository page
(you are the owner of `christechinnovation70-max/CHRISTECH-NETBRIDGE-`, so you
have the needed permission).

### 1. Code security and analysis

1. Open https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE- and
   tap the **Settings** tab (on a phone: tap the gear icon or the Settings tab
   near the top of the repository page).
2. In the left sidebar tap **Security** (URL:
   `https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/settings/security_analysis`;
   older layouts label this page **Code security and analysis**).
3. Turn on each of the following, one by one:

   | Setting | Action | Why |
   |---|---|---|
   | **Dependency graph** | On | Required by the blocking `Dependency review` job |
   | **Dependabot alerts** | On | Alerts for vulnerable dependencies |
   | **Dependabot security updates** | On | Automatic fix PRs (config: `.github/dependabot.yml`) |
   | **Secret scanning** | On | Enables **Push protection** below |
   | **Push protection** | On | Blocks commits that contain a detected secret |
   | **CodeQL analysis** / **Code scanning** | Leave **Off** (or do not configure *Default setup*) | The CodeQL workflow (`.github/workflows/codeql.yml`, advanced setup) already runs `java-kotlin` + `c-cpp`; enabling default setup would duplicate it |

   Note: *Secret scanning* and *Push protection* are available here because the
   repository is **public**. *Code scanning* must stay on the workflow-based
   setup already in the repo.

### 2. Protect the `main` branch

1. Open `https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/settings/branches`
   (**Settings → Rules → Rulesets** or **Settings → Branches** depending on the
   UI version) and tap **Add classic branch protection rule** (or
   **New ruleset → New branch ruleset**).
2. Branch name pattern: `main`.
3. Enable **Require status checks to pass before merging** and **Require
   branches to be up to date before merging**.
4. In the status check search box add these exact check names (they appear
   after the workflows have run at least once on a PR, which they have):

   - `Android build & Kotlin tests`
   - `CMake configure, C++17 tests & clang-tidy`
   - `Formatting (Spotless + clang-format)`
   - `Workflows, YAML & shell scripts`
   - `Secret detection (gitleaks)`
   - `Dependency review (pull requests)`
   - `Analyze (java-kotlin)`
   - `Analyze (c-cpp)`

   Optional: also enable **Require a pull request before merging** (1 approval)
   and **Require linear history**. Do **not** enable *Require deployments* or
   force-push restrictions you do not intend to enforce.

### 3. Labels

Labels `security, android, native, cloud, backend, ci, documentation,
dependencies, gradle` are already created (GitHub defaults also exist). If one
is missing, create it under **Issues → Labels**
(`https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/labels`).
See `documentation/development/labels.md`.

### 4. Milestones and tracking issues (already created)

Milestones `M0`–`M5` and one tracking issue per milestone
(`#2` M1 … `#6` M5, see `documentation/development/roadmap.md`) already exist:
https://github.com/christechinnovation70-max/CHRISTECH-NETBRIDGE-/milestones.
Nothing to create; close the M0 issue when PR #1 is merged if desired.

### 5. Verify

- **Settings → Security** should show *Secret scanning*, *Push protection*,
  *Dependabot alerts*, *Dependabot security updates* and *Dependency graph* as
  enabled.
- Open PR #1; every required check above should show a green tick. After this
  page is configured, a red check blocks merge.

The setup report (`docs/SETUP-REPORT.md`) records which of these were verified
during the initial environment setup. The agent's sandbox token cannot change
or read these admin settings (GitHub returns `403 Resource not accessible by
integration`), so they must be enabled from the GitHub UI by the repository
owner.
