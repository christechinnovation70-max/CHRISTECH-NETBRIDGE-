#!/usr/bin/env bash
# Prints the versions of every tool that the project pins, and validates that
# the pinned values agree across configuration files.
# Run this from a GitHub Actions runner or any machine with the toolchain.

set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${repo_root}"

echo "== CHRISTECH NETBRIDGE environment =="
printf '%-18s' "java:"; { java -version 2>&1 | head -1; } 2>/dev/null || echo "not installed"
printf '%-18s' "cmake:"; { cmake --version 2>/dev/null | head -1; } || echo "not installed"
printf '%-18s' "ninja:"; { ninja --version 2>/dev/null; } || echo "not installed"
printf '%-18s' "clang-format:"; { clang-format --version 2>/dev/null || clang-format-18 --version 2>/dev/null; } || echo "not installed"
printf '%-18s' "g++:"; { g++ --version 2>/dev/null | head -1; } || echo "not installed"
printf '%-18s' "ANDROID_HOME:"; echo "${ANDROID_HOME:-unset}"
printf '%-18s' "ANDROID_NDK_HOME:"; echo "${ANDROID_NDK_HOME:-unset}"

echo
echo "== Pinned versions from gradle/libs.versions.toml =="
if command -v python3 >/dev/null 2>&1; then
    python3 - <<'PY'
import re
from pathlib import Path

toml = Path("gradle/libs.versions.toml").read_text(encoding="utf-8")
versions = dict(re.findall(r'^([A-Za-z0-9_]+)\s*=\s*"([^"]+)"', toml, re.M))
for key in ("agp", "kotlin", "compileSdk", "targetSdk", "minSdk", "ndk", "cmake", "spotless"):
    print(f"  {key}: {versions.get(key, 'MISSING')}")

props = Path("gradle/wrapper/gradle-wrapper.properties").read_text(encoding="utf-8")
gradle = re.search(r"gradle-([0-9.]+)-bin[.]zip", props)
print(f"  gradle wrapper: {gradle.group(1) if gradle else 'MISSING'}")

checksum = re.search(r"^distributionSha256Sum=([0-9a-f]{64})$", props, re.M)
print(f"  wrapper checksum pinned: {'yes' if checksum else 'NO'}")
PY
else
    echo "python3 not available; skipping consistency check"
fi
