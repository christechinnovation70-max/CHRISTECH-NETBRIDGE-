#include <gtest/gtest.h>

#include <string>

#include "netbridge/tunnel/tunnel_state.h"

namespace {

TEST(TunnelStateTest, HasStableNames) {
    using netbridge::tunnel::TunnelState;
    using netbridge::tunnel::toString;
    EXPECT_EQ(std::string{toString(TunnelState::kStopped)}, "stopped");
    EXPECT_EQ(std::string{toString(TunnelState::kStarting)}, "starting");
    EXPECT_EQ(std::string{toString(TunnelState::kConnected)}, "connected");
    EXPECT_EQ(std::string{toString(TunnelState::kReconnecting)}, "reconnecting");
    EXPECT_EQ(std::string{toString(TunnelState::kStopping)}, "stopping");
    EXPECT_EQ(std::string{toString(TunnelState::kFailed)}, "failed");
}

}  // namespace
