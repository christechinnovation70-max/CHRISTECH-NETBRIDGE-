#!/usr/bin/env bash
# Verify formatting without modifying files. Used by CI.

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

status=0
mapfile -t cpp_files < <(git ls-files 'native/*.cpp' 'native/*.cc' 'native/*.c' 'native/*.h' 'native/*.hpp')
for file in "${cpp_files[@]}"; do
    if ! "${clang_format_bin}" --style=file --dry-run --Werror "${file}" 2>/dev/null; then
        echo "Formatting violation: ${file}"
        status=1
    fi
done

if [[ "${FORMAT_NATIVE_ONLY:-0}" == "1" ]]; then
    exit "${status}"
fi

if command -v java >/dev/null 2>&1 && [[ -x ./gradlew ]]; then
    ./gradlew --quiet spotlessCheck
else
    echo "!! Skipping Kotlin format check: Java is not installed in this environment."
fi

exit "${status}"
