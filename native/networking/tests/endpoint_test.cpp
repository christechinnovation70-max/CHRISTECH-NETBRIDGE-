#include <gtest/gtest.h>

#include "netbridge/networking/endpoint.h"

namespace {

using netbridge::networking::Endpoint;

TEST(EndpointTest, ParsesHostAndPort) {
    Endpoint endpoint{"", 0};
    const auto status = Endpoint::parse("gateway.example.net:8443", endpoint);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(endpoint.host(), "gateway.example.net");
    EXPECT_EQ(endpoint.port(), 8443);
    EXPECT_EQ(endpoint.toString(), "gateway.example.net:8443");
}

TEST(EndpointTest, ParsesIpv6StyleHost) {
    Endpoint endpoint{"", 0};
    const auto status = Endpoint::parse("[2001:db8::1]:443", endpoint);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(endpoint.host(), "[2001:db8::1]");
    EXPECT_EQ(endpoint.port(), 443);
}

TEST(EndpointTest, RejectsEmptyInput) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("", endpoint).isError());
}

TEST(EndpointTest, RejectsMissingPort) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("gateway.example.net", endpoint).isError());
}

TEST(EndpointTest, RejectsPortZero) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("gateway.example.net:0", endpoint).isError());
}

TEST(EndpointTest, RejectsPortOutOfRange) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("gateway.example.net:65536", endpoint).isError());
}

TEST(EndpointTest, RejectsNonNumericPort) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("gateway.example.net:https", endpoint).isError());
}

TEST(EndpointTest, RejectsHostWithInvalidCharacters) {
    Endpoint endpoint{"", 0};
    EXPECT_TRUE(Endpoint::parse("bad host;drop table:443", endpoint).isError());
}

TEST(EndpointTest, RejectsOverlongHost) {
    Endpoint endpoint{"", 0};
    const std::string longHost(300, 'a');
    EXPECT_TRUE(Endpoint::parse(longHost + ":443", endpoint).isError());
}

}  // namespace
