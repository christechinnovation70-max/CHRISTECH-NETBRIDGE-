package com.christech.netbridge.gateway

import org.junit.Assert.assertEquals
import org.junit.Test

class GatewayModuleTest {
    @Test
    fun moduleNameIsStable() {
        assertEquals("netbridge-gateway", GatewayModule.NAME)
    }
}
