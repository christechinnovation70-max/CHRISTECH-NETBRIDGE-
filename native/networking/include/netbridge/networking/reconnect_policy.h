#pragma once

#include <chrono>
#include <cstdint>

namespace netbridge::networking {

/// Exponential backoff with a cap, used to pace automatic reconnection.
///
/// Pure policy object: no clocks, no I/O, trivially testable on the host and
/// on device. Jitter is applied by the caller using the device's secure RNG.
class ReconnectPolicy final {
public:
    ReconnectPolicy(std::chrono::milliseconds initialDelay, std::chrono::milliseconds maxDelay,
                    std::uint32_t maxAttempts)
        : m_initialDelay(initialDelay), m_maxDelay(maxDelay), m_maxAttempts(maxAttempts) {}

    [[nodiscard]] static ReconnectPolicy defaults() {
        return ReconnectPolicy{std::chrono::milliseconds{1000}, std::chrono::milliseconds{60000},
                               10U};
    }

    /// Returns the delay before the next attempt and advances the attempt counter.
    /// Attempt 1 returns `initialDelay`, attempt 2 double, capped at `maxDelay`.
    [[nodiscard]] std::chrono::milliseconds nextDelay();

    [[nodiscard]] std::uint32_t attemptsUsed() const noexcept {
        return m_attempts;
    }
    [[nodiscard]] bool exhausted() const noexcept {
        return m_attempts >= m_maxAttempts;
    }
    void reset() noexcept {
        m_attempts = 0U;
    }

private:
    std::chrono::milliseconds m_initialDelay;
    std::chrono::milliseconds m_maxDelay;
    std::uint32_t m_maxAttempts;
    std::uint32_t m_attempts = 0U;
};

}  // namespace netbridge::networking
