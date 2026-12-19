## Summary

<!-- What changed and why? Link the issue. -->

## How it was tested

- [ ] Native C++17 tests (`scripts/run-native-tests.sh`) — if `native/` changed
- [ ] Native format (`scripts/check-format.sh`) — if `native/` changed
- [ ] Android build + Kotlin tests — verified by CI (*Build & Test* workflow)
- [ ] Formatting — verified by CI (*Quality* workflow)

## Checklist

- [ ] No secrets, keys, tokens or passwords added
- [ ] No new dependency without justification in `gradle/libs.versions.toml`
- [ ] Inputs validated at boundaries (Kotlin + native)
- [ ] Explicit authorisation required for new connection paths
- [ ] No custom cryptography
- [ ] Threat model / docs updated if needed
- [ ] Does not bypass operator billing, access controls or network restrictions
