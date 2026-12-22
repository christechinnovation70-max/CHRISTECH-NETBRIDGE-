#pragma once

#include <cstdint>
#include <string>

#include "netbridge/common/status.h"

namespace netbridge::networking {

/// A validated network endpoint (host + TCP/UDP port).
///
/// Parsing is strict and accepts exactly three host forms:
///
///   * DNS name       `gateway.example.net:8443`   (RFC 1123 labels)
///   * IPv4 literal   `192.0.2.10:443`
///   * IPv6 literal   `[2001:db8::1]:443`          (brackets are mandatory)
///
/// It rejects empty input, ports outside 1-65535, malformed brackets, invalid
/// DNS labels (empty labels, leading/trailing hyphens, labels > 63 characters,
/// non-ASCII-alphanumeric characters), malformed IPv4 literals (wrong octet
/// count, values > 255, leading zeros, empty octets) and malformed or
/// unbracketed IPv6 literals. This is the first line of defence against
/// malformed input arriving from cloud coordination or peer devices.
///
/// The host is stored exactly as supplied, including the brackets for IPv6
/// literals, so `toString()` round-trips the original `host:port` text.
class Endpoint final {
public:
    Endpoint(std::string host, std::uint16_t port) : m_host(std::move(host)), m_port(port) {}

    [[nodiscard]] static common::Status parse(const std::string& text, Endpoint& out);

    [[nodiscard]] const std::string& host() const noexcept {
        return m_host;
    }
    [[nodiscard]] std::uint16_t port() const noexcept {
        return m_port;
    }
    [[nodiscard]] std::string toString() const;

private:
    std::string m_host;
    std::uint16_t m_port;
};

}  // namespace netbridge::networking
