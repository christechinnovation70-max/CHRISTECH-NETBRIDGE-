#include "netbridge/tunnel/tunnel_state.h"

namespace netbridge::tunnel {

const char* toString(TunnelState state) {
    switch (state) {
        case TunnelState::kStopped:
            return "stopped";
        case TunnelState::kStarting:
            return "starting";
        case TunnelState::kConnected:
            return "connected";
        case TunnelState::kReconnecting:
            return "reconnecting";
        case TunnelState::kStopping:
            return "stopping";
        case TunnelState::kFailed:
            return "failed";
    }
    return "unknown";
}

}  // namespace netbridge::tunnel
