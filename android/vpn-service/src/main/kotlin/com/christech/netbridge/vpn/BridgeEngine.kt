package com.christech.netbridge.vpn

/**
 * Placeholder facade for the future native networking engine.
 *
 * The real implementation will load `libnetbridge.so` and delegate to the
 * C++17 modules under `native/`. This class exists so the development
 * environment can be compiled and tested end-to-end.
 */
class BridgeEngine {
    fun version(): String = "0.1.0-dev"
}
