#include "netbridge/networking/frame_codec.h"

namespace netbridge::networking {

namespace {

constexpr std::size_t kHeaderSize = 4;

void writeUint32BigEndian(std::uint32_t value, std::uint8_t* dst) {
    dst[0] = static_cast<std::uint8_t>((value >> 24U) & 0xFFU);
    dst[1] = static_cast<std::uint8_t>((value >> 16U) & 0xFFU);
    dst[2] = static_cast<std::uint8_t>((value >> 8U) & 0xFFU);
    dst[3] = static_cast<std::uint8_t>(value & 0xFFU);
}

std::uint32_t readUint32BigEndian(const std::uint8_t* src) {
    return (static_cast<std::uint32_t>(src[0]) << 24U) |
           (static_cast<std::uint32_t>(src[1]) << 16U) |
           (static_cast<std::uint32_t>(src[2]) << 8U) |
           static_cast<std::uint32_t>(src[3]);
}

}  // namespace

std::vector<std::uint8_t> FrameCodec::encode(const std::vector<std::uint8_t>& payload) {
    std::vector<std::uint8_t> out(kHeaderSize + payload.size());
    writeUint32BigEndian(static_cast<std::uint32_t>(payload.size()), out.data());
    std::copy(payload.begin(), payload.end(), out.begin() + static_cast<std::ptrdiff_t>(kHeaderSize));
    return out;
}

common::Status FrameCodec::readHeaderLength(const std::vector<std::uint8_t>& header,
                                            std::size_t& lengthOut) {
    if (header.size() != kHeaderSize) {
        return common::Status::error("frame header must be exactly 4 bytes");
    }
    const std::uint32_t length = readUint32BigEndian(header.data());
    if (length > kMaxFrameBytes) {
        return common::Status::error("frame length exceeds maximum allowed size");
    }
    lengthOut = static_cast<std::size_t>(length);
    return common::Status::ok();
}

common::Status FrameCodec::decode(const std::vector<std::uint8_t>& buffer,
                                  std::vector<std::uint8_t>& payloadOut,
                                  std::size_t& consumedOut) {
    if (buffer.size() < kHeaderSize) {
        return common::Status::error("buffer too small to contain a frame header");
    }

    std::size_t length = 0;
    const common::Status headerStatus = readHeaderLength(
        std::vector<std::uint8_t>(buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(kHeaderSize)),
        length);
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
