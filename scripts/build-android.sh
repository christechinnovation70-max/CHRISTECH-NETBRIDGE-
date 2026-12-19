#!/usr/bin/env bash
# Run the full Android validation locally or on a runner:
#   debug APK build -> lint -> Kotlin unit tests (all modules).
#
# Requires JDK 17 and the Android SDK + NDK. In the Arena sandbox these are not
# installed; GitHub Actions runs the same steps in the "Build & Test" workflow.

set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${repo_root}"

if ! command -v java >/dev/null 2>&1; then
  echo "Java 17 is required (not found on PATH). Run this via GitHub Actions instead." >&2
  exit 1
fi

echo "==> Building debug APK (Kotlin + C++17 native library)"
./gradlew :android:app:assembleDebug --stacktrace

echo "==> Verifying native libraries in APK"
apk="$(find android/app/build/outputs/apk/debug -maxdepth 1 -name '*.apk' -print -quit)"
if [ -z "${apk}" ]; then
  echo "No debug APK found" >&2
  exit 1
fi
unzip -l "${apk}" > /tmp/apk-contents.txt
for abi in armeabi-v7a arm64-v8a; do
  if ! grep -q "lib/${abi}/libnetbridge.so" /tmp/apk-contents.txt; then
    echo "Missing lib/${abi}/libnetbridge.so in ${apk}" >&2
    exit 1
  fi
done
echo "OK: ${apk}"

echo "==> Running Android lint"
./gradlew :android:app:lintDebug :android:vpn-service:lintDebug \
          :android:gateway:lintDebug :android:receiver:lintDebug

echo "==> Running Kotlin unit tests"
./gradlew :android:app:testDebugUnitTest \
          :android:gateway:testDebugUnitTest \
          :android:receiver:testDebugUnitTest \
          :android:vpn-service:testDebugUnitTest
