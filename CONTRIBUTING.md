# Contributing to CHRISTECH NETBRIDGE

Thank you for helping build secure, lightweight Android connectivity.

## Ground rules

1. **No secrets in commits** — no passwords, API keys, keystores, private keys
   or tokens. Use `.env.example` placeholders. gitleaks runs on every push.
2. **No network-policy circumvention** — the project must not attempt to bypass
   MTN Zambia billing, access controls or network restrictions. Any zero-rated
   or sponsored connectivity must be implemented only through an authorised
   operator agreement or a documented access mechanism.
3. **Do not invent cryptography** — use established, audited protocols and
   libraries. Document protocol choices.
4. **Explicit authorisation** — every device connection requires the device
   owner's explicit authorisation. Never auto-trust a new peer.
5. **No empty placeholders** — mark work in progress clearly with a tracking
   issue; never present stubs as finished features.

## Workflow

1. Fork or branch from the current working branch.
2. Keep changes small and focused; one concern per pull request.
3. Add or update tests for every behavioural change.
4. Make sure all CI checks pass (see `DEVELOPMENT.md`).
5. Fill in the pull-request template, including the security checklist.

## Coding standards

- **Kotlin** — official Kotlin style; 4-space indent; 120-column limit; trailing
  commas allowed. Enforced by Spotless + ktlint (`./gradlew spotlessApply`).
- **C++17** — Google style via `.clang-format` (clang-format 18); 4-space
  indent; 100-column limit. Enforced by `scripts/check-format.sh`.
- **Naming**
  - Kotlin: `PascalCase` classes, `camelCase` functions/properties,
    `SCREAMING_SNAKE_CASE` top-level constants.
  - C++: `PascalCase` types, `camelCase` functions, `m_` prefix for private
    members, `kCamelCase` constants, `lower_case` namespaces.
- **Native code** must compile warning-free with the flags in
  `cmake/CompilerWarnings.cmake` (warnings are errors) and pass clang-tidy.

## Commit messages

Use conventional prefixes: `feat:`, `fix:`, `build:`, `ci:`, `docs:`, `test:`,
`refactor:`, `security:`, `chore:`.

Example: `feat(networking): add endpoint parser for host:port validation`

## Pull requests

- Link the related issue.
- Describe **what changed**, **why**, and **how it was tested**.
- Note any version pin changes and update `documentation/development/toolchain.md`.
- Do not include generated build output.

## Licensing

By contributing you agree your work is licensed under the Apache License 2.0
(see `LICENSE`).
