#include <gtest/gtest.h>

#include <string>

#include "netbridge/networking/endpoint.h"

namespace {

using netbridge::common::Status;
using netbridge::networking::Endpoint;

std::string parseError(const std::string& text) {
    Endpoint endpoint{"", 0};
    const Status status = Endpoint::parse(text, endpoint);
    if (status.isOk()) {
        return {};
    }
    return status.message();
}

void expectAccepts(const std::string& text, const std::string& expectedHost,
                   std::uint16_t expectedPort) {
    Endpoint endpoint{"", 0};
    const Status status = Endpoint::parse(text, endpoint);
    ASSERT_TRUE(status.isOk()) << text << " -> " << status.message();
    EXPECT_EQ(endpoint.host(), expectedHost) << text;
    EXPECT_EQ(endpoint.port(), expectedPort) << text;
    EXPECT_EQ(endpoint.toString(), expectedHost + ":" + std::to_string(expectedPort)) << text;
}

void expectRejects(const std::string& text) {
    Endpoint endpoint{"", 0};
    const Status status = Endpoint::parse(text, endpoint);
    EXPECT_TRUE(status.isError()) << "expected rejection: " << text;
}

// ---------------------------------------------------------------------------
// Positive cases: DNS names, IPv4 literals, bracketed IPv6 literals
// ---------------------------------------------------------------------------

TEST(EndpointTest, ParsesHostAndPort) {
    Endpoint endpoint{"", 0};
    const auto status = Endpoint::parse("gateway.example.net:8443", endpoint);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(endpoint.host(), "gateway.example.net");
    EXPECT_EQ(endpoint.port(), 8443);
    EXPECT_EQ(endpoint.toString(), "gateway.example.net:8443");
}

TEST(EndpointTest, AcceptsValidDnsNames) {
    expectAccepts("a:1", "a", 1);
    expectAccepts("localhost:8080", "localhost", 8080);
    expectAccepts("gateway.example.net:8443", "gateway.example.net", 8443);
    expectAccepts("relay-01.eu-west.example.org:443", "relay-01.eu-west.example.org", 443);
    expectAccepts("xn--bcher-kva.example:443", "xn--bcher-kva.example", 443);
    expectAccepts("0.example.com:443", "0.example.com", 443);
    // Trailing root dot is a valid fully-qualified name.
    expectAccepts("gateway.example.net.:443", "gateway.example.net.", 443);
    // Maximum total length (253): 63 + 1 + 63 + 1 + 63 + 1 + 59 + ... = 253.
    const std::string label63(63, 'a');
    const std::string maxName =
        label63 + "." + label63 + "." + label63 + "." + std::string(253 - 3 * 63 - 3, 'b');
    ASSERT_EQ(maxName.size(), 253U);
    expectAccepts(maxName + ":443", maxName, 443);
}

TEST(EndpointTest, AcceptsPortBoundaries) {
    expectAccepts("gateway.example.net:1", "gateway.example.net", 1);
    expectAccepts("gateway.example.net:65535", "gateway.example.net", 65535);
}

TEST(EndpointTest, AcceptsValidIpv4Literals) {
    expectAccepts("0.0.0.0:443", "0.0.0.0", 443);
    expectAccepts("127.0.0.1:8080", "127.0.0.1", 8080);
    expectAccepts("192.0.2.10:443", "192.0.2.10", 443);
    expectAccepts("255.255.255.255:65535", "255.255.255.255", 65535);
}

TEST(EndpointTest, AcceptsValidBracketedIpv6Literals) {
    expectAccepts("[::1]:443", "[::1]", 443);
    expectAccepts("[::]:443", "[::]", 443);
    expectAccepts("[2001:db8::1]:443", "[2001:db8::1]", 443);
    expectAccepts("[2001:0db8:0000:0000:0000:0000:0000:0001]:443",
                  "[2001:0db8:0000:0000:0000:0000:0000:0001]", 443);
    expectAccepts("[fe80::1]:8443", "[fe80::1]", 8443);
    expectAccepts("[2001:db8:0:0:1:0:0:1]:443", "[2001:db8:0:0:1:0:0:1]", 443);
    expectAccepts("[1:2:3:4:5:6:7:8]:443", "[1:2:3:4:5:6:7:8]", 443);
    // Embedded IPv4 forms.
    expectAccepts("[::ffff:192.0.2.1]:443", "[::ffff:192.0.2.1]", 443);
    expectAccepts("[::192.0.2.1]:443", "[::192.0.2.1]", 443);
    expectAccepts("[64:ff9b::192.0.2.33]:443", "[64:ff9b::192.0.2.33]", 443);
    // Uppercase hex digits are valid.
    expectAccepts("[2001:DB8::A]:443", "[2001:DB8::A]", 443);
}

// ---------------------------------------------------------------------------
// Negative cases: overall shape and ports
// ---------------------------------------------------------------------------

TEST(EndpointTest, RejectsEmptyInput) {
    expectRejects("");
}

TEST(EndpointTest, RejectsMissingPort) {
    expectRejects("gateway.example.net");
}

TEST(EndpointTest, RejectsPortZero) {
    expectRejects("gateway.example.net:0");
}

TEST(EndpointTest, RejectsPortOutOfRange) {
    expectRejects("gateway.example.net:65536");
    expectRejects("gateway.example.net:99999");
}

TEST(EndpointTest, RejectsNonNumericPort) {
    expectRejects("gateway.example.net:https");
    expectRejects("gateway.example.net:80x");
    expectRejects("gateway.example.net:-1");
    expectRejects("gateway.example.net:+80");
}

TEST(EndpointTest, RejectsHostWithInvalidCharacters) {
    expectRejects("bad host;drop table:443");
    expectRejects("bad host:443");
    expectRejects("gateway.example.net/path:443");
}

TEST(EndpointTest, RejectsOverlongHost) {
    const std::string longHost(300, 'a');
    expectRejects(longHost + ":443");
    // 254 characters is one above the DNS maximum.
    const std::string label63(63, 'a');
    const std::string tooLong =
        label63 + "." + label63 + "." + label63 + "." + std::string(254 - 3 * 63 - 3, 'b');
    ASSERT_EQ(tooLong.size(), 254U);
    expectRejects(tooLong + ":443");
}

// ---------------------------------------------------------------------------
// Negative cases: DNS label structure
// ---------------------------------------------------------------------------

TEST(EndpointTest, RejectsEmptyDnsLabels) {
    expectRejects(".example.net:443");
    expectRejects("gateway..example.net:443");
    expectRejects("gateway.example.net..:443");
}

TEST(EndpointTest, RejectsDnsLabelsWithLeadingOrTrailingHyphen) {
    expectRejects("-gateway.example.net:443");
    expectRejects("gateway-.example.net:443");
    expectRejects("gateway.-example.net:443");
    expectRejects("gateway.example-.net:443");
}

TEST(EndpointTest, RejectsOverlongDnsLabel) {
    const std::string label64(64, 'a');
    expectRejects(label64 + ".example.net:443");
    expectRejects("gateway." + label64 + ":443");
}

TEST(EndpointTest, RejectsDnsNamesWithIllegalCharacters) {
    expectRejects("gate_way.example.net:443");
    expectRejects("gateway!.example.net:443");
    expectRejects("gateway.example.net,:443");
    expectRejects("g\u00e4teway.example:443");  // non-ASCII must be punycoded
}

TEST(EndpointTest, RejectsHostThatIsOnlyADot) {
    expectRejects(".:443");
}

// ---------------------------------------------------------------------------
// Negative cases: IPv4 literals
// ---------------------------------------------------------------------------

TEST(EndpointTest, RejectsMalformedIpv4Literals) {
    expectRejects("1.2.3:443");      // only three octets
    expectRejects("1.2.3.4.5:443");  // five octets
    expectRejects("256.0.0.1:443");  // octet out of range
    expectRejects("1.2.3.256:443");  // last octet out of range
    expectRejects("999.1.1.1:443");  // octet out of range
    expectRejects("1.2.3.:443");     // empty final octet
    expectRejects(".1.2.3:443");     // empty first octet
    expectRejects("1..3.4:443");     // empty octet
    expectRejects("01.2.3.4:443");   // leading zero is ambiguous
    expectRejects("1.2.3.4.:443");   // trailing dot on an IPv4 candidate
    expectRejects("12345:443");      // all digits, not a hostname or IPv4
    expectRejects("0.0.0.0.0:443");  // five octets
}

// ---------------------------------------------------------------------------
// Negative cases: bracketed IPv6 literals and brackets
// ---------------------------------------------------------------------------

TEST(EndpointTest, RejectsMalformedBrackets) {
    expectRejects("[2001:db8::1:443");           // missing closing bracket
    expectRejects("2001:db8::1]:443");           // missing opening bracket
    expectRejects("[2001:db8::1]:443]");         // trailing junk after the port
    expectRejects("[[2001:db8::1]]:443");        // doubled brackets
    expectRejects("[gateway.example.net]:443");  // DNS name in brackets
    expectRejects("[192.0.2.1]:443");            // IPv4 literal in brackets
    expectRejects("[2001:db8::1]443");           // no colon before the port
    expectRejects("[2001:db8::1]");              // no port at all
    expectRejects("[]:443");                     // empty brackets
    expectRejects("[:443");                      // stray opening bracket
    expectRejects("2001:db8::1]:443");           // stray closing bracket
    expectRejects("[2001:db8::1]:443:80");       // extra colon after the address
}

TEST(EndpointTest, RejectsMalformedIpv6Literals) {
    expectRejects("[2001:db8:::1]:443");            // ":::"
    expectRejects("[2001:db8::1::1]:443");          // two "::" compressions
    expectRejects("[12345::1]:443");                // group longer than 4 hex digits
    expectRejects("[2001:db8:0:0:0:0:0:0:1]:443");  // nine groups
    expectRejects("[1:2:3:4:5:6:7::8]:443");        // "::" plus eight groups
    expectRejects("[2001:db8:1:2:3:4:5]:443");      // seven groups without "::"
    expectRejects("[2001:db8::g]:443");             // non-hex digit
    expectRejects("[:1]:443");                      // leading single colon
    expectRejects("[1:]:443");                      // trailing single colon
    expectRejects("[2001:db8::1:::]:443");          // trailing ":::"
    expectRejects("[::ffff:999.0.2.1]:443");        // invalid embedded IPv4
    expectRejects("[::ffff:192.0.2]:443");          // embedded IPv4 with 3 octets
    expectRejects("[fe80::1%eth0]:443");            // zone identifiers are not allowed
    expectRejects("[2001:db8::1 ]:443");            // whitespace inside the literal
    expectRejects("[2001:db8::1|foo]:443");         // illegal character
}

TEST(EndpointTest, RejectsUnbracketedIpv6Literals) {
    // host:port syntax requires brackets around IPv6 literals.
    expectRejects("2001:db8::1:443");
    expectRejects("::1:443");
    expectRejects("2001:db8::1");
    expectRejects("fe80::1:8443");
}

TEST(EndpointTest, ReturnsADescriptiveErrorForRejectedInput) {
    EXPECT_NE(parseError("").find("empty"), std::string::npos);
    EXPECT_NE(parseError("gateway.example.net").find("host:port"), std::string::npos);
    EXPECT_NE(parseError("gateway.example.net:0").find("port"), std::string::npos);
    EXPECT_NE(parseError("gateway..example.net:443").find("DNS"), std::string::npos);
    EXPECT_NE(parseError("256.0.0.1:443").find("IPv4"), std::string::npos);
    EXPECT_NE(parseError("[2001:db8::g]:443").find("IPv6"), std::string::npos);
    EXPECT_NE(parseError("2001:db8::1:443").find("bracket"), std::string::npos);
}

TEST(EndpointTest, FailedParseLeavesOutputUntouched) {
    Endpoint endpoint{"original.example", 1234};
    EXPECT_TRUE(Endpoint::parse("bad host:443", endpoint).isError());
    EXPECT_EQ(endpoint.host(), "original.example");
    EXPECT_EQ(endpoint.port(), 1234);
}

}  // namespace
