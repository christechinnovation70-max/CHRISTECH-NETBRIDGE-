# GitHub labels and milestones

Create these labels (Settings → Issues → Labels) if they do not exist.
`gh` alternative (requires repo admin):

```bash
for l in "type: bug:#d73a4a" "type: feature:#a2eeef" "type: security:#b60205" \
         "area: android:#1d76db" "area: native:#5319e7" "area: cloud:#006b75" \
         "area: backend:#0052cc" "area: ci:#fbca04" "area: docs:#0e8a16" \
         "dependencies:#0366d6" "good first issue:#7057ff" "help wanted:#008672"; do
  name="${l%%:*}"; rest="${l#*:}"; color="${rest##*:}"
  gh label create "$name" --color "${color#\#}" --force
done
```

## Suggested milestones (roadmap-aligned)

| Milestone | Scope |
|---|---|
| `M0 — Environment` | Toolchain, CI, docs, security defaults (this setup) |
| `M1 — Secure pairing` | Device pairing, key storage, authorisation UX |
| `M2 — Encrypted transport` | TLS 1.3 / Noise-based transport over the framing layer |
| `M3 — VPN integration` | Android `VpnService` tunnel, traffic isolation |
| `M4 — Gateway & receiver` | Remote gateway connectivity, reconnection, monitoring |
| `M5 — Cloud coordination` | Authentication, device coordination, optional relay |
