#include <gtest/gtest.h>

#include <chrono>

#include "netbridge/networking/reconnect_policy.h"

namespace {

using netbridge::networking::ReconnectPolicy;
using std::chrono::milliseconds;

TEST(ReconnectPolicyTest, DoublesDelayUpToCap) {
    ReconnectPolicy policy{milliseconds{1000}, milliseconds{5000}, 10U};

    EXPECT_EQ(policy.nextDelay(), milliseconds{1000});
    EXPECT_EQ(policy.nextDelay(), milliseconds{2000});
    EXPECT_EQ(policy.nextDelay(), milliseconds{4000});
    EXPECT_EQ(policy.nextDelay(), milliseconds{5000});
    EXPECT_EQ(policy.nextDelay(), milliseconds{5000});
}

TEST(ReconnectPolicyTest, TracksExhaustion) {
    ReconnectPolicy policy{milliseconds{1000}, milliseconds{5000}, 2U};

    EXPECT_FALSE(policy.exhausted());
    static_cast<void>(policy.nextDelay());
    EXPECT_FALSE(policy.exhausted());
    static_cast<void>(policy.nextDelay());
    EXPECT_TRUE(policy.exhausted());
    EXPECT_EQ(policy.attemptsUsed(), 2U);
    // Further calls keep returning the cap without advancing the counter.
    EXPECT_EQ(policy.nextDelay(), milliseconds{5000});
    EXPECT_EQ(policy.attemptsUsed(), 2U);
}

TEST(ReconnectPolicyTest, ResetRestartsSequence) {
    ReconnectPolicy policy = ReconnectPolicy::defaults();
    static_cast<void>(policy.nextDelay());
    static_cast<void>(policy.nextDelay());
    policy.reset();

    EXPECT_EQ(policy.attemptsUsed(), 0U);
    EXPECT_FALSE(policy.exhausted());
    EXPECT_EQ(policy.nextDelay(), milliseconds{1000});
}

TEST(ReconnectPolicyTest, DefaultsAreSane) {
    ReconnectPolicy policy = ReconnectPolicy::defaults();
    EXPECT_EQ(policy.nextDelay(), milliseconds{1000});
    EXPECT_EQ(policy.attemptsUsed(), 1U);
}

}  // namespace
