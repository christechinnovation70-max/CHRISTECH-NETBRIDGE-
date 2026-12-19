#!/usr/bin/env bash
# Apply the project's canonical formatting to native C++ sources and
# (when a JDK is available) to Kotlin/Gradle sources via Spotless.

set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${repo_root}"

clang_format_bin="${CLANG_FORMAT:-}"
if [[ -z "${clang_format_bin}" ]]; then
    for candidate in clang-format clang-format-18 clang-format-17 clang-format-16; do
        if command -v "${candidate}" >/dev/null 2>&1; then
            clang_format_bin="${candidate}"
            break
        fi
    done
fi

if [[ -z "${clang_format_bin}" ]]; then
    echo "clang-format not found (set CLANG_FORMAT or install clang-format 18)." >&2
    exit 1
fi

echo "==> Formatting C/C++ sources with ${clang_format_bin}"
mapfile -t cpp_files < <(git ls-files 'native/*.cpp' 'native/*.cc' 'native/*.c' 'native/*.h' 'native/*.hpp')
if [[ ${#cpp_files[@]} -gt 0 ]]; then
    "${clang_format_bin}" -i --style=file "${cpp_files[@]}"
fi

if [[ "${FORMAT_NATIVE_ONLY:-0}" == "1" ]]; then
    exit 0
fi

if command -v java >/dev/null 2>&1 && [[ -x ./gradlew ]]; then
    echo "==> Formatting Kotlin/Gradle sources with Spotless"
    ./gradlew --quiet spotlessApply
else
    echo "!! Skipping Kotlin formatting: Java is not installed in this environment."
    echo "   Run ./gradlew spotlessApply on a machine (or CI) with JDK 17."
fi
