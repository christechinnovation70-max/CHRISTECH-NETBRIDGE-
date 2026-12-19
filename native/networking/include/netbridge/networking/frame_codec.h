#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "netbridge/common/status.h"

namespace netbridge::networking {

/// Length-prefixed framing used for device-to-device messages.
///
/// Wire format: 4-byte big-endian unsigned payload length followed by the
/// payload bytes. Encrypted transport (TLS/Noise) will run on top of this
/// framing layer; it is deliberately not implemented here.
class FrameCodec final {
public:
    /// Hard upper bound per frame (1 MiB) to bound memory use on low-end
    /// devices and to reject obviously malformed input early.
    static constexpr std::size_t kMaxFrameBytes = std::size_t{1024} * std::size_t{1024};

    static std::vector<std::uint8_t> encode(const std::vector<std::uint8_t>& payload);

    [[nodiscard]] static common::Status decode(const std::vector<std::uint8_t>& buffer,
                                               std::vector<std::uint8_t>& payloadOut,
                                               std::size_t& consumedOut);

    [[nodiscard]] static common::Status readHeaderLength(const std::vector<std::uint8_t>& header,
                                                         std::size_t& lengthOut);
};

}  // namespace netbridge::networking
