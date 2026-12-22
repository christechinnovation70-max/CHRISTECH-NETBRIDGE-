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
    /// Size of the big-endian length prefix that precedes every payload.
    static constexpr std::size_t kHeaderSize = 4;

    /// Hard upper bound per frame payload (1 MiB) to bound memory use on
    /// low-end devices and to reject obviously malformed input early.
    static constexpr std::size_t kMaxFrameBytes = std::size_t{1024} * std::size_t{1024};

    /// Encodes `payload` into a complete frame (4-byte length prefix + payload).
    ///
    /// On success `frameOut` holds the frame. If `payload.size()` exceeds
    /// kMaxFrameBytes the call returns an explicit error Status: truncating the
    /// payload to the cap, or wrapping the length field, is never permitted.
    /// `frameOut` is left empty on every failure path. The bound is enforced on
    /// the encoding side as well as on decoding.
    [[nodiscard]] static common::Status encode(const std::vector<std::uint8_t>& payload,
                                               std::vector<std::uint8_t>& frameOut);

    /// Decodes one frame from the start of `buffer`.
    ///
    /// On success `payloadOut` receives the payload and `consumedOut` the total
    /// number of bytes read (header + payload). On any failure both `payloadOut`
    /// and `consumedOut` are reset to empty and 0 respectively, so callers can
    /// never observe stale results from an earlier call.
    [[nodiscard]] static common::Status decode(const std::vector<std::uint8_t>& buffer,
                                               std::vector<std::uint8_t>& payloadOut,
                                               std::size_t& consumedOut);

    /// Reads the payload length from a 4-byte header.
    ///
    /// Rejects headers that are not exactly 4 bytes and lengths above
    /// kMaxFrameBytes. On failure `lengthOut` is reset to 0.
    [[nodiscard]] static common::Status readHeaderLength(const std::vector<std::uint8_t>& header,
                                                         std::size_t& lengthOut);
};

}  // namespace netbridge::networking
