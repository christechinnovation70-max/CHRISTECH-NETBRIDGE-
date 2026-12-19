#pragma once

#include <string>

namespace netbridge::common {

/// Lightweight result type for operations that can fail with a message.
/// Keeps native code free of exceptions across the JNI boundary.
class Status final {
public:
    Status() = default;
    static Status ok() {
        return Status{};
    }
    static Status error(std::string message) {
        return Status{std::move(message), false};
    }

    [[nodiscard]] bool isOk() const noexcept {
        return m_ok;
    }
    [[nodiscard]] bool isError() const noexcept {
        return !m_ok;
    }
    [[nodiscard]] const std::string& message() const noexcept {
        return m_message;
    }

private:
    Status(std::string message, bool ok) : m_message(std::move(message)), m_ok(ok) {}

    std::string m_message;
    bool m_ok = true;
};

}  // namespace netbridge::common
