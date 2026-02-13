#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf8_to_utf16(const char *buf, size_t len, char16_t *utf16_output);

TEST(SimdutfConvertUtf8ToUtf16, EmptyInput) {
    char16_t output[256];
    size_t result = simdutf_convert_utf8_to_utf16("", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf8ToUtf16, PureASCII) {
    const char *input = "Hello!";
    char16_t output[32];
    size_t result = simdutf_convert_utf8_to_utf16(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], u'H');
    EXPECT_EQ(output[5], u'!');
}

TEST(SimdutfConvertUtf8ToUtf16, TwoByteSequence) {
    // 0xC3 0xA9 (UTF-8) -> U+00E9 (é)
    const char input[] = {(char)0xC3, (char)0xA9};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 2, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x00E9);
}

TEST(SimdutfConvertUtf8ToUtf16, ThreeByteSequence) {
    // 0xE4 0xB8 0xAD (UTF-8) -> U+4E2D (中)
    const char input[] = {(char)0xE4, (char)0xB8, (char)0xAD};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 3, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x4E2D);
}

TEST(SimdutfConvertUtf8ToUtf16, FourByteSequence) {
    // 0xF0 0x9F 0x98 0x80 (UTF-8) -> U+1F600 (😀) -> surrogate pair 0xD83D 0xDE00
    const char input[] = {(char)0xF0, (char)0x9F, (char)0x98, (char)0x80};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 4, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ(output[0], 0xD83D);
    EXPECT_EQ(output[1], 0xDE00);
}

TEST(SimdutfConvertUtf8ToUtf16, MixedContent) {
    // "Aé中😀" in UTF-8
    const char input[] = {0x41, (char)0xC3, (char)0xA9, (char)0xE4, (char)0xB8, (char)0xAD, (char)0xF0, (char)0x9F, (char)0x98, (char)0x80};
    char16_t output[8];
    size_t result = simdutf_convert_utf8_to_utf16(input, 10, output);
    EXPECT_EQ(result, 5); // A(1) + é(1) + 中(1) + 😀(2) = 5
    EXPECT_EQ(output[0], u'A');
    EXPECT_EQ(output[1], 0x00E9);
    EXPECT_EQ(output[2], 0x4E2D);
    EXPECT_EQ(output[3], 0xD83D);
    EXPECT_EQ(output[4], 0xDE00);
}

TEST(SimdutfConvertUtf8ToUtf16, LargeInput) {
    std::string input(1000, 'A');
    std::vector<char16_t> output(1000);
    size_t result = simdutf_convert_utf8_to_utf16(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf8ToUtf16, InvalidSequence) {
    // Invalid UTF-8 continuation byte without leading byte
    const char input[] = {(char)0x80};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToUtf16, TruncatedSequence) {
    // Incomplete two-byte sequence
    const char input[] = {(char)0xC3};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToUtf16, Overlong) {
    // Overlong encoding of 'A' (should be 1 byte, not 2)
    const char input[] = {(char)0xC1, (char)0x81};
    char16_t output[4];
    size_t result = simdutf_convert_utf8_to_utf16(input, 2, output);
    EXPECT_EQ(result, 0); // Error
}
