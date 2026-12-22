package com.christech.netbridge.vpn

import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test

/**
 * Exercises the real JNI call into `libnetbridge.so`.
 *
 * The host build of the library is produced by `scripts/build-host-jni.sh`
 * and placed in `native/build/host-jni`, which the root build adds to
 * `java.library.path`.
 */
class BridgeEngineTest {
    @Test
    fun versionComesFromNativeLibrary() {
        val version = BridgeEngine().version()
        assertTrue("native version must be a semantic version: $version", SEMANTIC_VERSION.matches(version))
        assertEquals(NativeBridge.nativeVersion(), version)
    }

    @Test
    fun nativeLibraryAnswersTheCall() {
        val libraryName = BridgeEngine().libraryName()
        assertEquals(NativeBridge.nativeLibraryName(), libraryName)
        assertTrue("unexpected library name: $libraryName", libraryName.startsWith("libnetbridge.so"))
    }

    private companion object {
        val SEMANTIC_VERSION = Regex("""^\d+\.\d+\.\d+$""")
    }
}
