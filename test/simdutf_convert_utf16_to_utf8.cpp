#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf16_to_utf8(const char16_t *buf, size_t len, char *utf8_output);

TEST(SimdutfConvertUtf16ToUtf8, EmptyInput) {
    char output[256];
    size_t result = simdutf_convert_utf16_to_utf8(u"", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf16ToUtf8, PureASCII) {
    const char16_t *input = u"Hello!";
    char output[32];
    size_t result = simdutf_convert_utf16_to_utf8(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(memcmp(output, "Hello!", 6), 0);
}

TEST(SimdutfConvertUtf16ToUtf8, TwoByteUTF8) {
    // U+00E9 (é) -> 0xC3 0xA9 in UTF-8
    const char16_t input[] = {0x00E9};
    char output[4];
    size_t result = simdutf_convert_utf16_to_utf8(input, 1, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ((uint8_t)output[0], 0xC3);
    EXPECT_EQ((uint8_t)output[1], 0xA9);
}

TEST(SimdutfConvertUtf16ToUtf8, ThreeByteUTF8) {
    // U+4E2D (中) -> 0xE4 0xB8 0xAD in UTF-8
    const char16_t input[] = {0x4E2D};
    char output[4];
    size_t result = simdutf_convert_utf16_to_utf8(input, 1, output);
    EXPECT_EQ(result, 3);
    EXPECT_EQ((uint8_t)output[0], 0xE4);
    EXPECT_EQ((uint8_t)output[1], 0xB8);
    EXPECT_EQ((uint8_t)output[2], 0xAD);
}

TEST(SimdutfConvertUtf16ToUtf8, SurrogatePair) {
    // U+1F600 (😀) -> 0xD83D 0xDE00 in UTF-16, 0xF0 0x9F 0x98 0x80 in UTF-8
    const char16_t input[] = {0xD83D, 0xDE00};
    char output[8];
    size_t result = simdutf_convert_utf16_to_utf8(input, 2, output);
    EXPECT_EQ(result, 4);
    EXPECT_EQ((uint8_t)output[0], 0xF0);
    EXPECT_EQ((uint8_t)output[1], 0x9F);
    EXPECT_EQ((uint8_t)output[2], 0x98);
    EXPECT_EQ((uint8_t)output[3], 0x80);
}

TEST(SimdutfConvertUtf16ToUtf8, MixedContent) {
    // "Hello世界😀"
    const char16_t input[] = {u'H', u'e', u'l', u'l', u'o', 0x4E16, 0x754C, 0xD83D, 0xDE00};
    char output[32];
    size_t result = simdutf_convert_utf16_to_utf8(input, 9, output);
    EXPECT_EQ(result, 15); // ASCII(5) + 中文(3+3) + emoji(4) = 15
}

TEST(SimdutfConvertUtf16ToUtf8, LargeInput) {
    std::vector<char16_t> input(1000, u'A');
    std::vector<char> output(2000);
    size_t result = simdutf_convert_utf16_to_utf8(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf16ToUtf8, InvalidHighSurrogate) {
    // High surrogate without low surrogate
    const char16_t input[] = {0xD800};
    char output[8];
    size_t result = simdutf_convert_utf16_to_utf8(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf16ToUtf8, InvalidLowSurrogate) {
    // High surrogate followed by non-low surrogate
    const char16_t input[] = {0xD800, 0x0041};
    char output[8];
    size_t result = simdutf_convert_utf16_to_utf8(input, 2, output);
    EXPECT_EQ(result, 0); // Error
}
