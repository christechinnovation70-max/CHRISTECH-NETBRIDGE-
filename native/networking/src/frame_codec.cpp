#include "netbridge/networking/frame_codec.h"

#include <algorithm>
#include <string>
#include <utility>

namespace netbridge::networking {

namespace {

constexpr std::uint32_t kMaxFrameBytesUint32 =
    static_cast<std::uint32_t>(FrameCodec::kMaxFrameBytes);

void writeUint32BigEndian(std::uint32_t value, std::uint8_t* dst) {
    dst[0] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
    dst[1] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
    dst[2] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
    dst[3] = static_cast<std::uint8_t>(value & 0xFFU);
}

std::uint32_t readUint32BigEndian(const std::uint8_t* src) {
    return (static_cast<std::uint32_t>(src[0]) << 24U) |
           (static_cast<std::uint32_t>(src[1]) << 16U) |
           (static_cast<std::uint32_t>(src[2]) << 8U) | static_cast<std::uint32_t>(src[3]);
}

}  // namespace

common::Status FrameCodec::encode(const std::vector<std::uint8_t>& payload,
                                  std::vector<std::uint8_t>& frameOut) {
    // Never leave a previous frame behind if this call is rejected.
    frameOut.clear();

    if (payload.size() > kMaxFrameBytes) {
        return common::Status::error("payload size " + std::to_string(payload.size()) +
                                     " exceeds maximum frame payload of " +
                                     std::to_string(kMaxFrameBytes) + " bytes");
    }

    std::vector<std::uint8_t> frame(kHeaderSize + payload.size());
    writeUint32BigEndian(static_cast<std::uint32_t>(payload.size()), frame.data());
    std::copy(payload.begin(), payload.end(),
              frame.begin() + static_cast<std::ptrdiff_t>(kHeaderSize));
    frameOut = std::move(frame);
    return common::Status::ok();
}

common::Status FrameCodec::readHeaderLength(const std::vector<std::uint8_t>& header,
                                            std::size_t& lengthOut) {
    // Reset the output first so a rejected header never exposes an old value.
    lengthOut = 0;

    if (header.size() != kHeaderSize) {
        return common::Status::error("frame header must be exactly 4 bytes");
    }
    const std::uint32_t length = readUint32BigEndian(header.data());
    if (length > kMaxFrameBytesUint32) {
        return common::Status::error("frame length " + std::to_string(length) +
                                     " exceeds maximum frame payload of " +
                                     std::to_string(kMaxFrameBytes) + " bytes");
    }
    lengthOut = static_cast<std::size_t>(length);
    return common::Status::ok();
}

common::Status FrameCodec::decode(const std::vector<std::uint8_t>& buffer,
                                  std::vector<std::uint8_t>& payloadOut, std::size_t& consumedOut) {
    // Reset both outputs up front: every failure path below leaves them clean.
    payloadOut.clear();
    consumedOut = 0;

    if (buffer.size() < kHeaderSize) {
        return common::Status::error("buffer too small to contain a frame header");
    }

    const std::vector<std::uint8_t> header(
        buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(kHeaderSize));
    std::size_t length = 0;
    common::Status headerStatus = readHeaderLength(header, length);
    if (headerStatus.isError()) {
        return headerStatus;
    }

    const std::size_t total = kHeaderSize + length;
    if (buffer.size() < total) {
        return common::Status::error("buffer does not contain the full frame");
    }

    payloadOut.assign(buffer.begin() + static_cast<std::ptrdiff_t>(kHeaderSize),
                      buffer.begin() + static_cast<std::ptrdiff_t>(total));
    consumedOut = total;
    return common::Status::ok();
}

}  // namespace netbridge::networking
