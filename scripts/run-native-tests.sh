#!/usr/bin/env bash
# Configure, build and run the native (C++17) unit tests on the host machine.
#
# Usage:
#   scripts/run-native-tests.sh [--sanitizers] [--clean]
#
# Requirements: cmake >= 3.22, ninja, a C++17 compiler.
# On GitHub Actions these are preinstalled (cmake 3.31, ninja 1.13, g++ 13).

set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${repo_root}/native/build/host-tests"
sanitizers="OFF"
clean="0"

for arg in "$@"; do
    case "${arg}" in
        --sanitizers) sanitizers="ON" ;;
        --clean) clean="1" ;;
        -h|--help)
            sed -n '2,9p' "${BASH_SOURCE[0]}"
            exit 0
            ;;
        *)
            echo "Unknown argument: ${arg}" >&2
            exit 2
            ;;
    esac
done

if [[ "${clean}" == "1" ]]; then
    rm -rf "${build_dir}"
fi

echo "==> Configuring native tests (sanitizers=${sanitizers})"
cmake -S "${repo_root}/native" -B "${build_dir}" -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DNETBRIDGE_BUILD_TESTS=ON \
    -DNETBRIDGE_ENABLE_SANITIZERS="${sanitizers}"

echo "==> Building native tests"
cmake --build "${build_dir}" --parallel "$(nproc 2>/dev/null || echo 2)"

echo "==> Running native tests"
ctest --test-dir "${build_dir}" --output-on-failure --output-junit "${build_dir}/native-test-results.xml"
