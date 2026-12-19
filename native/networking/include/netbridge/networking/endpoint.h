#pragma once

#include <cstdint>
#include <string>

#include "netbridge/common/status.h"

namespace netbridge::networking {

/// A validated network endpoint (host + TCP/UDP port).
///
/// Parsing is strict: it rejects empty hosts, ports outside 1-65535 and
/// hosts containing characters that are not valid in DNS names or IP
/// literals. This is the first line of defence against malformed input
/// arriving from cloud coordination or peer devices.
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
