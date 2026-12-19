# Security checklist

## Every pull request

- [ ] No secrets, tokens, keys or passwords added (gitleaks green)
- [ ] New dependencies reviewed (Dependency Review, OSV green) and justified in `gradle/libs.versions.toml`
- [ ] External inputs validated (Kotlin and native boundaries)
- [ ] New device-connection paths require explicit authorisation
- [ ] No custom cryptography introduced
- [ ] Error messages and logs contain no secrets or internal details
- [ ] Threat model updated if the attack surface changed
- [ ] Tests include negative / malformed-input cases

## Release checklist

- [ ] All CI checks green on the release commit
- [ ] R8/minification enabled for release builds
- [ ] `android:allowBackup="false"` and no exported components without protection
- [ ] Release signing key stored outside the repository (CI secret)
- [ ] Secret scanning, push protection and Dependabot alerts enabled on the repository
- [ ] Dependency advisories triaged (OSV + Dependabot)
- [ ] Compliance review: no bypass of operator billing/access controls/restrictions
