package com.christech.netbridge.vpn

/**
 * Entry point to the native networking engine packaged in `libnetbridge.so`.
 *
 * The library is built from `native/` for `armeabi-v7a` and `arm64-v8a` (via
 * the Android NDK) and, for JVM unit tests, for the host machine. At this
 * milestone it exposes the native version and library identity through JNI;
 * tunnel, transport and pairing functions are added in later milestones.
 */
class BridgeEngine {
    /** Version reported by the native library. */
    fun version(): String = NativeBridge.nativeVersion()

    /** Name of the native library that answered the call. */
    fun libraryName(): String = NativeBridge.nativeLibraryName()
}
