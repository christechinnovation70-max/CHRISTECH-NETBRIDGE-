#include <gtest/gtest.h>

#include <string>

#include "netbridge/common/status.h"
#include "netbridge/common/version.h"

namespace {

TEST(VersionTest, ReturnsCompileTimeVersion) {
    const std::string expected = NETBRIDGE_VERSION;
    EXPECT_EQ(netbridge::common::version(), expected);
    EXPECT_FALSE(netbridge::common::version().empty());
}

TEST(StatusTest, OkByDefault) {
    const netbridge::common::Status status;
    EXPECT_TRUE(status.isOk());
    EXPECT_FALSE(status.isError());
    EXPECT_TRUE(status.message().empty());
}

TEST(StatusTest, CarriesErrorMessage) {
    const netbridge::common::Status status = netbridge::common::Status::error("boom");
    EXPECT_FALSE(status.isOk());
    EXPECT_TRUE(status.isError());
    EXPECT_EQ(status.message(), "boom");
}

}  // namespace
