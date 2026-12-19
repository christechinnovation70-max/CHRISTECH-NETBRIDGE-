package com.christech.netbridge.app

import android.app.Activity
import android.os.Bundle
import android.widget.TextView
import com.christech.netbridge.gateway.GatewayModule
import com.christech.netbridge.receiver.ReceiverModule
import com.christech.netbridge.vpn.BridgeEngine

/**
 * Minimal launcher activity used to verify that the Android modules compile,
 * link and launch together. Real NETBRIDGE UI arrives in milestone M1.
 */
class MainActivity : Activity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val status = listOf(
            GatewayModule.NAME,
            ReceiverModule.NAME,
            BridgeEngine().version(),
        ).joinToString(separator = "\n")
        setContentView(TextView(this).apply { text = status })
    }
}
