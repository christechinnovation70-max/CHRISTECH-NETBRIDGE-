package com.christech.netbridge.app

import com.christech.netbridge.gateway.GatewayModule
import com.christech.netbridge.receiver.ReceiverModule
import com.christech.netbridge.vpn.BridgeEngine
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test

class AppWiringTest {
    @Test
    fun modulesExposeNonEmptyIdentifiers() {
        assertTrue(GatewayModule.NAME.isNotEmpty())
        assertTrue(ReceiverModule.NAME.isNotEmpty())
        assertTrue(BridgeEngine().version().isNotEmpty())
    }

    @Test
    fun gatewayAndReceiverNamesDiffer() {
        assertFalse(GatewayModule.NAME == ReceiverModule.NAME)
    }
}
