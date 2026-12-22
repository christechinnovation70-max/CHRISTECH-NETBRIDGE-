#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "netbridge/networking/frame_codec.h"

namespace {

using netbridge::common::Status;
using netbridge::networking::FrameCodec;

std::vector<std::uint8_t> encodeOrFail(const std::vector<std::uint8_t>& payload) {
    std::vector<std::uint8_t> frame;
    const Status status = FrameCodec::encode(payload, frame);
    EXPECT_TRUE(status.isOk()) << status.message();
    return frame;
}

TEST(FrameCodecTest, EncodesHeaderAndPayload) {
    const std::vector<std::uint8_t> payload{0x01U, 0x02U, 0x03U};
    const auto frame = encodeOrFail(payload);
    ASSERT_EQ(frame.size(), 4U + payload.size());
    EXPECT_EQ(frame[0], 0x00U);
    EXPECT_EQ(frame[1], 0x00U);
    EXPECT_EQ(frame[2], 0x00U);
    EXPECT_EQ(frame[3], 0x03U);
    EXPECT_EQ(frame[4], 0x01U);
    EXPECT_EQ(frame[5], 0x02U);
    EXPECT_EQ(frame[6], 0x03U);
}

TEST(FrameCodecTest, RoundTripsPayload) {
    const std::vector<std::uint8_t> payload{0xDEU, 0xADU, 0xBEU, 0xEFU};
    const auto frame = encodeOrFail(payload);

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(decoded, payload);
    EXPECT_EQ(consumed, frame.size());
}

TEST(FrameCodecTest, RoundTripsEmptyPayload) {
    const std::vector<std::uint8_t> payload;
    const auto frame = encodeOrFail(payload);

    std::vector<std::uint8_t> decoded{0xFFU};
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 4U);
}

TEST(FrameCodecTest, DecodesPayloadFollowedByExtraData) {
    const std::vector<std::uint8_t> payload{0x42U};
    auto buffer = encodeOrFail(payload);
    buffer.push_back(0x99U);

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(buffer, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(decoded, payload);
    EXPECT_EQ(consumed, 5U);
}

TEST(FrameCodecTest, RejectsBufferShorterThanHeader) {
    const std::vector<std::uint8_t> buffer{0x00U, 0x01U};
    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    EXPECT_TRUE(FrameCodec::decode(buffer, decoded, consumed).isError());
}

TEST(FrameCodecTest, RejectsTruncatedPayload) {
    const std::vector<std::uint8_t> payload{0x01U, 0x02U, 0x03U, 0x04U};
    auto frame = encodeOrFail(payload);
    frame.pop_back();

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    EXPECT_TRUE(FrameCodec::decode(frame, decoded, consumed).isError());
}

TEST(FrameCodecTest, RejectsOversizedLength) {
    // 0xFFFFFFFF length header must be rejected before allocating.
    const std::vector<std::uint8_t> buffer{0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U};
    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    EXPECT_TRUE(FrameCodec::decode(buffer, decoded, consumed).isError());
}

TEST(FrameCodecTest, AcceptsPayloadExactlyAtMaximumSize) {
    // Payload of exactly kMaxFrameBytes (1 MiB) is valid and must encode and
    // decode without error.
    const std::vector<std::uint8_t> payload(FrameCodec::kMaxFrameBytes, 0xABU);
    std::vector<std::uint8_t> frame;
    const auto encodeStatus = FrameCodec::encode(payload, frame);
    ASSERT_TRUE(encodeStatus.isOk()) << encodeStatus.message();
    ASSERT_EQ(frame.size(), FrameCodec::kHeaderSize + FrameCodec::kMaxFrameBytes);

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto decodeStatus = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(decodeStatus.isOk()) << decodeStatus.message();
    EXPECT_EQ(decoded.size(), FrameCodec::kMaxFrameBytes);
    EXPECT_EQ(decoded, payload);
    EXPECT_EQ(consumed, frame.size());
}

TEST(FrameCodecTest, RejectsEncodingPayloadOneByteAboveMaximum) {
    // kMaxFrameBytes + 1 must be rejected explicitly by encode(); it must not
    // be truncated or wrapped into a length that looks valid.
    const std::vector<std::uint8_t> payload(FrameCodec::kMaxFrameBytes + 1U, 0xCDU);
    std::vector<std::uint8_t> frame{0xAAU, 0xBBU};  // stale content must be cleared

    const auto status = FrameCodec::encode(payload, frame);
    ASSERT_TRUE(status.isError());
    EXPECT_NE(status.message().find("exceeds"), std::string::npos) << status.message();
    EXPECT_TRUE(frame.empty());
}

TEST(FrameCodecTest, RejectsEncodingAboveMaximumWithoutTruncation) {
    // An oversized payload must not be silently truncated to kMaxFrameBytes.
    // If it were, the frame header would advertise kMaxFrameBytes and the
    // encoded frame would have kHeaderSize + kMaxFrameBytes bytes. Neither may
    // happen: the call fails and no frame bytes are produced.
    const std::vector<std::uint8_t> payload(FrameCodec::kMaxFrameBytes + 1U, 0x5AU);
    std::vector<std::uint8_t> frame;
    const auto status = FrameCodec::encode(payload, frame);
    ASSERT_TRUE(status.isError());
    EXPECT_TRUE(frame.empty());

    // The advertised length in a header for this size would be 0x00100001.
    // Confirm that value is itself rejected on decode, so a truncated frame
    // could never round-trip as if it were valid.
    const std::vector<std::uint8_t> header{0x00U, 0x10U, 0x00U, 0x01U};
    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    EXPECT_TRUE(FrameCodec::decode(header, decoded, consumed).isError());
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 0U);
}

TEST(FrameCodecTest, RejectsDecodeOfLengthOneByteAboveMaximum) {
    // A header advertising kMaxFrameBytes + 1 (0x00100001) must be rejected.
    const std::vector<std::uint8_t> buffer{0x00U, 0x10U, 0x00U, 0x01U};
    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(buffer, decoded, consumed);
    ASSERT_TRUE(status.isError());
    EXPECT_NE(status.message().find("exceeds"), std::string::npos) << status.message();
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 0U);
}

TEST(FrameCodecTest, FailedDecodeClearsStaleOutputs) {
    // Pre-populate outputs to prove every failure path resets them.
    const std::vector<std::uint8_t> truncated{0x00U, 0x00U, 0x00U, 0x08U, 0x01U};
    std::vector<std::uint8_t> decoded{0x01U, 0x02U, 0x03U};
    std::size_t consumed = 99U;

    EXPECT_TRUE(FrameCodec::decode(truncated, decoded, consumed).isError());
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 0U);

    decoded = {0x04U, 0x05U};
    consumed = 7U;
    const std::vector<std::uint8_t> tooShort{0x00U};
    EXPECT_TRUE(FrameCodec::decode(tooShort, decoded, consumed).isError());
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 0U);

    decoded = {0x06U};
    consumed = 3U;
    const std::vector<std::uint8_t> oversized{0xFFU, 0xFFU, 0xFFU, 0xFFU};
    EXPECT_TRUE(FrameCodec::decode(oversized, decoded, consumed).isError());
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 0U);
}

TEST(FrameCodecTest, ReadHeaderLengthResetsOutputOnFailure) {
    std::size_t length = 1234U;
    const std::vector<std::uint8_t> shortHeader{0x00U, 0x00U};
    EXPECT_TRUE(FrameCodec::readHeaderLength(shortHeader, length).isError());
    EXPECT_EQ(length, 0U);

    length = 4321U;
    const std::vector<std::uint8_t> oversizedHeader{0x00U, 0x10U, 0x00U, 0x01U};
    EXPECT_TRUE(FrameCodec::readHeaderLength(oversizedHeader, length).isError());
    EXPECT_EQ(length, 0U);

    length = 99U;
    const std::vector<std::uint8_t> validHeader{0x00U, 0x00U, 0x00U, 0x05U};
    ASSERT_TRUE(FrameCodec::readHeaderLength(validHeader, length).isOk());
    EXPECT_EQ(length, 5U);
}

TEST(FrameCodecTest, HeaderSizeMatchesWireFormat) {
    EXPECT_EQ(FrameCodec::kHeaderSize, 4U);
    EXPECT_EQ(FrameCodec::kMaxFrameBytes, std::size_t{1024} * std::size_t{1024});
}

}  // namespace
