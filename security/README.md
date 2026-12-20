# Security directory

This directory holds security artefacts that are not tied to a single code
module.

- `checklist.md` — release and pull-request security checklists.
- Threat model: `../documentation/security/threat-model.md`
- Secure coding guidelines: `../documentation/security/secure-coding-guidelines.md`
- Policy: `../SECURITY.md`
- Secret detection config: `../.gitleaks.toml` (extends the built-in default
  ruleset; only `.env.example` and `.env.sample` are allowlisted)
