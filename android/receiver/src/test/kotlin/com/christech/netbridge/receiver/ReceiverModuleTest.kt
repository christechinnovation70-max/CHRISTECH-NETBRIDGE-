package com.christech.netbridge.receiver

import org.junit.Assert.assertEquals
import org.junit.Test

class ReceiverModuleTest {
    @Test
    fun moduleNameIsStable() {
        assertEquals("netbridge-receiver", ReceiverModule.NAME)
    }
}
