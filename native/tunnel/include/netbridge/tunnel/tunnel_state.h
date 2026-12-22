#pragma once

namespace netbridge::tunnel {

/// States of a tunnel session. Mirrors the future Android VpnService lifecycle.
enum class TunnelState {
    kStopped = 0,
    kStarting = 1,
    kConnected = 2,
    kReconnecting = 3,
    kStopping = 4,
    kFailed = 5,
};

[[nodiscard]] const char* toString(TunnelState state);

}  // namespace netbridge::tunnel
