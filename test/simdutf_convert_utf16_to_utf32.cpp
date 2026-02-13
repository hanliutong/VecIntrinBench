#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf16_to_utf32(const char16_t *buf, size_t len, char32_t *utf32_output);

TEST(SimdutfConvertUtf16ToUtf32, EmptyInput) {
    char32_t output[256];
    size_t result = simdutf_convert_utf16_to_utf32(u"", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf16ToUtf32, PureASCII) {
    const char16_t *input = u"Hello!";
    char32_t output[32];
    size_t result = simdutf_convert_utf16_to_utf32(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], U'H');
    EXPECT_EQ(output[5], U'!');
}

TEST(SimdutfConvertUtf16ToUtf32, BMPCharacter) {
    // U+4E2D (中) in BMP
    const char16_t input[] = {0x4E2D};
    char32_t output[4];
    size_t result = simdutf_convert_utf16_to_utf32(input, 1, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x00004E2D);
}

TEST(SimdutfConvertUtf16ToUtf32, SurrogatePair) {
    // U+1F600 (😀) -> 0xD83D 0xDE00 in UTF-16
    const char16_t input[] = {0xD83D, 0xDE00};
    char32_t output[4];
    size_t result = simdutf_convert_utf16_to_utf32(input, 2, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x0001F600);
}

TEST(SimdutfConvertUtf16ToUtf32, MultipleSurrogatePairs) {
    // Two emoji characters
    const char16_t input[] = {0xD83D, 0xDE00, 0xD83D, 0xDE01};
    char32_t output[4];
    size_t result = simdutf_convert_utf16_to_utf32(input, 4, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ(output[0], 0x0001F600);
    EXPECT_EQ(output[1], 0x0001F601);
}

TEST(SimdutfConvertUtf16ToUtf32, MixedContent) {
    // "Hello😀"
    const char16_t input[] = {u'H', u'e', u'l', u'l', u'o', 0xD83D, 0xDE00};
    char32_t output[16];
    size_t result = simdutf_convert_utf16_to_utf32(input, 7, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], U'H');
    EXPECT_EQ(output[5], 0x0001F600);
}

TEST(SimdutfConvertUtf16ToUtf32, LargeInput) {
    std::vector<char16_t> input(1000, u'A');
    std::vector<char32_t> output(1000);
    size_t result = simdutf_convert_utf16_to_utf32(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf16ToUtf32, InvalidHighSurrogate) {
    // High surrogate without low surrogate
    const char16_t input[] = {0xD800};
    char32_t output[4];
    size_t result = simdutf_convert_utf16_to_utf32(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf16ToUtf32, InvalidLowSurrogate) {
    // High surrogate followed by non-low surrogate
    const char16_t input[] = {0xD800, 0x0041};
    char32_t output[4];
    size_t result = simdutf_convert_utf16_to_utf32(input, 2, output);
    EXPECT_EQ(result, 0); // Error
}
