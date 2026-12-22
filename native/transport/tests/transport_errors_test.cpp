#include <gtest/gtest.h>

#include "netbridge/transport/transport_errors.h"

namespace {

TEST(TransportErrorsTest, MapsKnownCodes) {
    using netbridge::transport::describeError;
    EXPECT_EQ(describeError(0), "ok");
    EXPECT_EQ(describeError(1), "connection refused");
    EXPECT_EQ(describeError(4), "transport is not authorised");
}

TEST(TransportErrorsTest, MapsUnknownCodes) {
    EXPECT_EQ(netbridge::transport::describeError(9999), "unknown transport error");
}

}  // namespace
