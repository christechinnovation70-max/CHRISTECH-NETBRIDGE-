#include "netbridge/networking/reconnect_policy.h"

namespace netbridge::networking {

std::chrono::milliseconds ReconnectPolicy::nextDelay() {
    if (m_attempts >= m_maxAttempts) {
        return m_maxDelay;
    }

    std::chrono::milliseconds delay = m_initialDelay;
    for (std::uint32_t i = 0U; i < m_attempts && delay < m_maxDelay; ++i) {
        delay *= 2;
    }
    if (delay > m_maxDelay) {
        delay = m_maxDelay;
    }
    ++m_attempts;
    return delay;
}

}  // namespace netbridge::networking
