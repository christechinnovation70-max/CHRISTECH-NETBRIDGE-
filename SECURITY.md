# Security Policy

CHRISTECH NETBRIDGE handles device-to-device connectivity and therefore treats
security as a first-class requirement.

## Reporting a vulnerability

**Do not open a public issue for security problems.**

Report privately through GitHub's *Security → Report a vulnerability* feature
for this repository. Include:

- a description of the issue and its impact,
- reproduction steps or a proof of concept,
- affected files/versions (commit SHA if possible).

We aim to acknowledge reports within 7 days and to provide a remediation plan
within 30 days.

## Repository security defaults

| Control | Status |
|---|---|
| Secret scanning (GitHub) | Enable in repository settings (Settings → Code security). Documented in `documentation/security/threat-model.md`. |
| Push protection | Recommended: enable in Settings → Code security |
| Dependabot alerts + security updates | Enable in Settings → Code security; config in `.github/dependabot.yml` |
| gitleaks secret detection | Every push and PR (`.github/workflows/security.yml`) |
| Dependency review | Every PR |
| OSV vulnerability scan | Push to main, PR and weekly schedule |
| CodeQL analysis | Java/Kotlin + C/C++ (`.github/workflows/codeql.yml`) |
| Least-privilege `permissions` | Every workflow sets `permissions: contents: read` by default |
| Workflow actions pinned | All `uses:` pinned to full commit SHAs |
| Gradle wrapper integrity | `gradle/actions/wrapper-validation` + pinned SHA-256 |
| Native sanitizers | ASan + UBSan in the native test job |

## Secrets

- Never commit passwords, API keys, private keys, tokens or keystores.
- `.env.example` and `.env.sample` contain placeholders only.
- `.gitignore` blocks `.env*` (except templates), keystores and signing files.
- Rotate any credential immediately if it is accidentally committed, then use
  GitHub secret scanning / gitleaks to confirm removal.

## Dependency and supply chain

- All versions are pinned in `gradle/libs.versions.toml`, `native/CMakeLists.txt`
  and the workflow files.
- Native test dependency (GoogleTest) is fetched by URL **with a SHA-256 hash**.
- GitHub Actions are pinned to commit SHAs.
- No custom cryptography is written; use audited libraries (e.g., TLS 1.3 via
  the platform, or libsodium/Noise where justified and documented).

## Threat model and secure coding

- [documentation/security/threat-model.md](documentation/security/threat-model.md)
- [documentation/security/secure-coding-guidelines.md](documentation/security/secure-coding-guidelines.md)
- [security/README.md](security/README.md)

## Compliance note

CHRISTECH NETBRIDGE must **not** be used to bypass MTN Zambia billing, access
controls or network restrictions. Any zero-rated or sponsored connectivity must
be implemented only through an authorised operator agreement or a documented
access mechanism.
