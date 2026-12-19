#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "netbridge/networking/frame_codec.h"

namespace {

using netbridge::networking::FrameCodec;

TEST(FrameCodecTest, EncodesHeaderAndPayload) {
    const std::vector<std::uint8_t> payload{0x01U, 0x02U, 0x03U};
    const auto frame = FrameCodec::encode(payload);
    ASSERT_EQ(frame.size(), 4U + payload.size());
    EXPECT_EQ(frame[0], 0x00U);
    EXPECT_EQ(frame[1], 0x00U);
    EXPECT_EQ(frame[2], 0x00U);
    EXPECT_EQ(frame[3], 0x03U);
}

TEST(FrameCodecTest, RoundTripsPayload) {
    const std::vector<std::uint8_t> payload{0xDEU, 0xADU, 0xBEU, 0xEFU};
    const auto frame = FrameCodec::encode(payload);

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(decoded, payload);
    EXPECT_EQ(consumed, frame.size());
}

TEST(FrameCodecTest, RoundTripsEmptyPayload) {
    const std::vector<std::uint8_t> payload;
    const auto frame = FrameCodec::encode(payload);

    std::vector<std::uint8_t> decoded{0xFFU};
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_TRUE(decoded.empty());
    EXPECT_EQ(consumed, 4U);
}

TEST(FrameCodecTest, DecodesPayloadFollowedByExtraData) {
    const std::vector<std::uint8_t> payload{0x42U};
    auto buffer = FrameCodec::encode(payload);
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
    auto frame = FrameCodec::encode(payload);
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

TEST(FrameCodecTest, AcceptsPayloadAtMaximumSize) {
    const std::vector<std::uint8_t> payload(FrameCodec::kMaxFrameBytes, 0xABU);
    const auto frame = FrameCodec::encode(payload);

    std::vector<std::uint8_t> decoded;
    std::size_t consumed = 0U;
    const auto status = FrameCodec::decode(frame, decoded, consumed);
    ASSERT_TRUE(status.isOk()) << status.message();
    EXPECT_EQ(decoded.size(), FrameCodec::kMaxFrameBytes);
}

}  // namespace
