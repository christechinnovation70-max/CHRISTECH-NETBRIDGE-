#include "netbridge/networking/endpoint.h"

#include <cstddef>
#include <string>

namespace netbridge::networking {

namespace {

constexpr std::size_t kMaxHostLength = 253;
constexpr std::size_t kMaxLabelLength = 63;
// Longest valid endpoint text: 253-character DNS name + ':' + 5-digit port.
constexpr std::size_t kMaxEndpointLength = kMaxHostLength + 1 + 5;
constexpr std::size_t kIpv4Octets = 4;
constexpr std::size_t kIpv6Groups = 8;

bool isAsciiDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isAsciiAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isAsciiAlnum(char c) {
    return isAsciiDigit(c) || isAsciiAlpha(c);
}

bool isAsciiHexDigit(char c) {
    return isAsciiDigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

/// Parses a non-empty run of decimal digits (no sign, no leading zero unless
/// the value is exactly "0") and requires it to be <= `maxValue`.
bool parseDecimalOctet(const std::string& text, std::size_t begin, std::size_t end,
                       std::uint32_t maxValue) {
    const std::size_t length = end - begin;
    if (length == 0 || length > 3) {
        return false;
    }
    if (length > 1 && text[begin] == '0') {
        return false;  // leading zeros are ambiguous (octal) and rejected
    }
    std::uint32_t value = 0;
    for (std::size_t i = begin; i < end; ++i) {
        if (!isAsciiDigit(text[i])) {
            return false;
        }
        value = value * 10U + static_cast<std::uint32_t>(text[i] - '0');
    }
    return value <= maxValue;
}

/// True when `host` is a dotted-quad IPv4 literal with 4 valid octets.
bool isValidIpv4Literal(const std::string& host) {
    std::size_t octets = 0;
    std::size_t begin = 0;
    for (std::size_t i = 0; i <= host.size(); ++i) {
        if (i == host.size() || host[i] == '.') {
            if (!parseDecimalOctet(host, begin, i, 255U)) {
                return false;
            }
            ++octets;
            begin = i + 1;
        }
    }
    return octets == kIpv4Octets;
}

/// True when text[begin, end) contains a '.' character.
bool containsDot(const std::string& text, std::size_t begin, std::size_t end) {
    for (std::size_t i = begin; i < end; ++i) {
        if (text[i] == '.') {
            return true;
        }
    }
    return false;
}

/// Parses one ':'-separated group of an IPv6 address, allowing the embedded
/// IPv4 form ("::ffff:192.0.2.1") only in the final group.
bool parseIpv6Group(const std::string& text, std::size_t begin, std::size_t end, bool allowIpv4) {
    const std::size_t length = end - begin;
    if (length == 0) {
        return false;
    }
    if (containsDot(text, begin, end)) {
        // Only the trailing group may be a dotted-quad IPv4 literal.
        return allowIpv4 && length <= 15 && isValidIpv4Literal(text.substr(begin, length));
    }
    if (length > 4) {
        return false;
    }
    for (std::size_t i = begin; i < end; ++i) {
        if (!isAsciiHexDigit(text[i])) {
            return false;
        }
    }
    return true;
}

/// Validates an IPv6 literal WITHOUT surrounding brackets (RFC 4291 text form).
bool isValidIpv6Literal(const std::string& host) {
    if (host.size() < 2 || host.size() > 45) {
        return false;
    }

    const std::size_t doubleColon = host.find("::");
    if (doubleColon != std::string::npos && host.find("::", doubleColon + 1) != std::string::npos) {
        return false;  // at most one "::" compression is allowed
    }
    if (host.front() == ':' && doubleColon != 0) {
        return false;  // leading ':' must be part of "::"
    }
    if (host.back() == ':' &&
        host.find("::", host.size() >= 2 ? host.size() - 2 : 0) == std::string::npos) {
        return false;  // trailing ':' must be part of "::"
    }

    std::size_t groups = 0;
    std::size_t begin = 0;
    for (std::size_t i = 0; i <= host.size(); ++i) {
        if (i != host.size() && host[i] != ':') {
            continue;
        }
        // An empty group is only legal as part of the "::" compression marker.
        if (i == begin) {
            begin = i + 1;
            continue;
        }
        const bool isLast = (i == host.size());
        if (!parseIpv6Group(host, begin, i, isLast)) {
            return false;
        }
        // An embedded IPv4 group occupies two 16-bit groups.
        const bool embeddedIpv4 = containsDot(host, begin, i);
        groups += embeddedIpv4 ? 2U : 1U;
        begin = i + 1;
    }

    if (groups > kIpv6Groups) {
        return false;
    }
    if (doubleColon == std::string::npos) {
        return groups == kIpv6Groups;
    }
    return groups < kIpv6Groups;  // "::" must stand for at least one group
}

/// Validates a single DNS label (RFC 1123): 1-63 ASCII letters/digits/hyphens,
/// starting and ending with an alphanumeric character.
bool isValidDnsLabel(const std::string& text, std::size_t begin, std::size_t end) {
    const std::size_t length = end - begin;
    if (length == 0 || length > kMaxLabelLength) {
        return false;
    }
    if (!isAsciiAlnum(text[begin]) || !isAsciiAlnum(text[end - 1])) {
        return false;
    }
    for (std::size_t i = begin; i < end; ++i) {
        if (!isAsciiAlnum(text[i]) && text[i] != '-') {
            return false;
        }
    }
    return true;
}

/// Validates a DNS host name: dot-separated labels, optional single trailing
/// dot, total length <= 253 characters. Purely numeric final labels (which
/// would make the host an IPv4 candidate) are accepted here only when the
/// caller has already established the host is not an IPv4 literal.
bool isValidDnsName(const std::string& host) {
    if (host.empty() || host.size() > kMaxHostLength) {
        return false;
    }
    const std::size_t lastDot = host.rfind('.');
    const bool hasTrailingDot = lastDot != std::string::npos && lastDot + 1 == host.size();
    const std::size_t end = hasTrailingDot ? host.size() - 1 : host.size();
    if (end == 0) {
        return false;
    }

    std::size_t begin = 0;
    for (std::size_t i = 0; i <= end; ++i) {
        if (i == end || host[i] == '.') {
            if (!isValidDnsLabel(host, begin, i)) {
                return false;
            }
            begin = i + 1;
        }
    }
    return true;
}

bool parsePort(const std::string& text, std::uint16_t& out) {
    if (text.empty() || text.size() > 5) {
        return false;
    }
    std::uint32_t value = 0;
    for (const char c : text) {
        if (!isAsciiDigit(c)) {
            return false;
        }
        value = value * 10U + static_cast<std::uint32_t>(c - '0');
        if (value > 65535U) {
            return false;
        }
    }
    if (value == 0U) {
        return false;
    }
    out = static_cast<std::uint16_t>(value);
    return true;
}

}  // namespace

common::Status Endpoint::parse(const std::string& text, Endpoint& out) {
    if (text.empty()) {
        return common::Status::error("endpoint is empty");
    }
    if (text.size() > kMaxEndpointLength) {
        return common::Status::error("endpoint is too long");
    }

    std::string host;
    std::string portText;

    if (text.front() == '[') {
        // Bracketed IPv6 literal: "[<address>]:<port>".
        const std::size_t closing = text.find(']');
        if (closing == std::string::npos) {
            return common::Status::error("endpoint is missing the closing ']'");
        }
        if (closing + 1 >= text.size() || text[closing + 1] != ':') {
            return common::Status::error("bracketed IPv6 endpoint must be followed by :port");
        }
        const std::string address = text.substr(1, closing - 1);
        if (!isValidIpv6Literal(address)) {
            return common::Status::error("endpoint contains an invalid IPv6 literal");
        }
        host = text.substr(0, closing + 1);
        portText = text.substr(closing + 2);
    } else {
        const std::size_t colon = text.rfind(':');
        if (colon == std::string::npos || colon == 0 || colon + 1 >= text.size()) {
            return common::Status::error("endpoint must be in host:port form");
        }
        host = text.substr(0, colon);
        portText = text.substr(colon + 1);

        if (host.find(':') != std::string::npos) {
            return common::Status::error(
                "unbracketed IPv6 literals are not allowed; use [address]:port");
        }
        if (host.find('[') != std::string::npos || host.find(']') != std::string::npos) {
            return common::Status::error("endpoint host contains malformed brackets");
        }

        // Decide between a dotted-quad IPv4 literal and a DNS name. A host made
        // only of digits and dots is an IPv4 candidate; anything else is a DNS
        // name (which may not contain only digits in its final label).
        bool allDigitsAndDots = true;
        for (const char c : host) {
            if (!isAsciiDigit(c) && c != '.') {
                allDigitsAndDots = false;
                break;
            }
        }
        if (allDigitsAndDots) {
            if (!isValidIpv4Literal(host)) {
                return common::Status::error("endpoint contains an invalid IPv4 literal");
            }
        } else if (!isValidDnsName(host)) {
            return common::Status::error("endpoint contains an invalid DNS host name");
        }
    }

    std::uint16_t port = 0;
    if (!parsePort(portText, port)) {
        return common::Status::error("endpoint port must be between 1 and 65535");
    }

    out = Endpoint{host, port};
    return common::Status::ok();
}

std::string Endpoint::toString() const {
    return m_host + ":" + std::to_string(static_cast<unsigned int>(m_port));
}

}  // namespace netbridge::networking
