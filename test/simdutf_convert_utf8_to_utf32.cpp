#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf8_to_utf32(const char *buf, size_t len, char32_t *utf32_output);

TEST(SimdutfConvertUtf8ToUtf32, EmptyInput) {
    char32_t output[256];
    size_t result = simdutf_convert_utf8_to_utf32("", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf8ToUtf32, PureASCII) {
    const char *input = "Hello!";
    char32_t output[32];
    size_t result = simdutf_convert_utf8_to_utf32(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], U'H');
    EXPECT_EQ(output[1], U'e');
    EXPECT_EQ(output[5], U'!');
}

TEST(SimdutfConvertUtf8ToUtf32, TwoByteSequence) {
    // 0xC3 0xA9 (UTF-8) -> U+00E9 (é)
    const char input[] = {(char)0xC3, (char)0xA9};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 2, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x00E9);
}

TEST(SimdutfConvertUtf8ToUtf32, ThreeByteSequence) {
    // 0xE4 0xB8 0xAD (UTF-8) -> U+4E2D (中)
    const char input[] = {(char)0xE4, (char)0xB8, (char)0xAD};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 3, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x4E2D);
}

TEST(SimdutfConvertUtf8ToUtf32, FourByteSequence) {
    // 0xF0 0x9F 0x98 0x80 (UTF-8) -> U+1F600 (😀)
    const char input[] = {(char)0xF0, (char)0x9F, (char)0x98, (char)0x80};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 4, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x1F600);
}

TEST(SimdutfConvertUtf8ToUtf32, MixedContent) {
    // "Aé中😀" in UTF-8
    const char input[] = {0x41, (char)0xC3, (char)0xA9, (char)0xE4, (char)0xB8, (char)0xAD, (char)0xF0, (char)0x9F, (char)0x98, (char)0x80};
    char32_t output[8];
    size_t result = simdutf_convert_utf8_to_utf32(input, 10, output);
    EXPECT_EQ(result, 4);
    EXPECT_EQ(output[0], U'A');
    EXPECT_EQ(output[1], 0x00E9);
    EXPECT_EQ(output[2], 0x4E2D);
    EXPECT_EQ(output[3], 0x1F600);
}

TEST(SimdutfConvertUtf8ToUtf32, LargeInput) {
    std::string input(1000, 'A');
    std::vector<char32_t> output(1000);
    size_t result = simdutf_convert_utf8_to_utf32(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf8ToUtf32, InvalidSequence) {
    // Invalid UTF-8 sequence (continuation byte without leading byte)
    const char input[] = {(char)0x80};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToUtf32, TruncatedSequence) {
    // Incomplete two-byte sequence
    const char input[] = {(char)0xC3};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToUtf32, Overlong) {
    // Overlong encoding of 'A' (should be 1 byte, not 2)
    const char input[] = {(char)0xC1, (char)0x81};
    char32_t output[4];
    size_t result = simdutf_convert_utf8_to_utf32(input, 2, output);
    EXPECT_EQ(result, 0); // Error
}
