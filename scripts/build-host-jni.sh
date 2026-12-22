#!/usr/bin/env bash
# Build the JNI library (libnetbridge.so) for the host machine so that JVM unit
# tests can call the real native functions.
#
# The output is written to native/build/host-jni, which the root Gradle build
# adds to java.library.path for every Test task. The same native/jni sources
# are compiled for the Android ABIs by Gradle externalNativeBuild.
#
# Usage:
#   scripts/build-host-jni.sh [--clean]
#
# Requirements: cmake >= 3.22, ninja, a C++17 compiler and a JDK (JAVA_HOME, or
# `java` on PATH) providing the JNI headers.

set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${repo_root}/native/build/host-jni"
clean="0"

for arg in "$@"; do
    case "${arg}" in
        --clean) clean="1" ;;
        -h|--help)
            sed -n '2,13p' "${BASH_SOURCE[0]}"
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

# Locate the JNI headers (jni.h and jni_md.h).
java_bin="$(command -v java || true)"
if [[ -n "${java_bin}" ]]; then
    java_home="${JAVA_HOME:-$(dirname "$(dirname "$(readlink -f "${java_bin}")")")}"
else
    java_home="${JAVA_HOME:-}"
fi

if [[ -z "${java_home}" || ! -f "${java_home}/include/jni.h" ]]; then
    echo "JNI headers not found (looked in '${java_home:-<unset>}/include')." >&2
    echo "Install a JDK 17+ and set JAVA_HOME, or run this via GitHub Actions." >&2
    exit 1
fi

case "$(uname -s)" in
    Linux) jni_platform_dir="${java_home}/include/linux" ;;
    Darwin) jni_platform_dir="${java_home}/include/darwin" ;;
    *)
        echo "Unsupported host platform: $(uname -s)" >&2
        exit 1
        ;;
esac

echo "==> Building host JNI library (JNI headers from ${java_home})"
cmake -S "${repo_root}/native" -B "${build_dir}" -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DNETBRIDGE_BUILD_TESTS=OFF \
    -DNETBRIDGE_BUILD_HOST_JNI=ON \
    -DCMAKE_LIBRARY_OUTPUT_DIRECTORY="${build_dir}" \
    -DCMAKE_CXX_FLAGS="-isystem ${java_home}/include -isystem ${jni_platform_dir}"

cmake --build "${build_dir}" --parallel "$(nproc 2>/dev/null || echo 2)"

library="${build_dir}/libnetbridge.so"
if [[ ! -f "${library}" ]]; then
    echo "Expected ${library} was not produced" >&2
    exit 1
fi
echo "OK: ${library}"
