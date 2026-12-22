package com.christech.netbridge.vpn

/**
 * Kotlin declarations for the JNI functions implemented in
 * `native/jni/netbridge_jni.cpp` and packaged as `libnetbridge.so`.
 *
 * The library is loaded once, on first use of this object. If it cannot be
 * loaded the JVM reports [UnsatisfiedLinkError] naming the missing library.
 */
internal object NativeBridge {
    /** Name passed to [System.loadLibrary] (without the `lib` prefix / `.so` suffix). */
    const val LIBRARY_NAME: String = "netbridge"

    init {
        System.loadLibrary(LIBRARY_NAME)
    }

    /** Returns the version of the native engine (`netbridge::common::version`). */
    external fun nativeVersion(): String

    /** Returns the name of the library that answered the call. */
    external fun nativeLibraryName(): String
}
