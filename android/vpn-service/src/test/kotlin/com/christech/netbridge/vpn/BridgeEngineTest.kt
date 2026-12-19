package com.christech.netbridge.vpn

import org.junit.Assert.assertEquals
import org.junit.Test

class BridgeEngineTest {
    @Test
    fun versionIsExposed() {
        assertEquals("0.1.0-dev", BridgeEngine().version())
    }
}
