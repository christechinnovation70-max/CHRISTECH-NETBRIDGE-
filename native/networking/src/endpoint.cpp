#include "netbridge/networking/endpoint.h"

#include <cctype>

namespace netbridge::networking {

namespace {

bool isValidHostChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '.' || c == '-' || c == ':' ||
           c == '[' || c == ']';
}

bool isValidHost(const std::string& host) {
    if (host.empty() || host.size() > 253) {
        return false;
    }
    for (const char c : host) {
        if (!isValidHostChar(c)) {
            return false;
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
        if (std::isdigit(static_cast<unsigned char>(c)) == 0) {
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
    if (text.size() > 260) {
        return common::Status::error("endpoint is too long");
    }

    const std::size_t colon = text.rfind(':');
    if (colon == std::string::npos || colon == 0 || colon + 1 >= text.size()) {
        return common::Status::error("endpoint must be in host:port form");
    }

    const std::string host = text.substr(0, colon);
    const std::string portText = text.substr(colon + 1);

    if (!isValidHost(host)) {
        return common::Status::error("endpoint host contains invalid characters");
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
