#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_utf16(const char32_t *buf, size_t len, char16_t *utf16_output);

TEST(SimdutfConvertUtf32ToUtf16, EmptyInput) {
    char16_t output[256];
    size_t result = simdutf_convert_utf32_to_utf16(U"", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf32ToUtf16, PureASCII) {
    const char32_t input[] = {U'H', U'e', U'l', U'l', U'o', U'!'};
    char16_t output[32];
    size_t result = simdutf_convert_utf32_to_utf16(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], u'H');
    EXPECT_EQ(output[5], u'!');
}

TEST(SimdutfConvertUtf32ToUtf16, BMPCharacter) {
    // U+4E2D (中) stays as single UTF-16 unit
    const char32_t input[] = {0x00004E2D};
    char16_t output[4];
    size_t result = simdutf_convert_utf32_to_utf16(input, 1, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x4E2D);
}

TEST(SimdutfConvertUtf32ToUtf16, SupplementaryCharacter) {
    // U+1F600 (😀) -> surrogate pair 0xD83D 0xDE00
    const char32_t input[] = {0x0001F600};
    char16_t output[4];
    size_t result = simdutf_convert_utf32_to_utf16(input, 1, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ(output[0], 0xD83D);
    EXPECT_EQ(output[1], 0xDE00);
}

TEST(SimdutfConvertUtf32ToUtf16, MultipleSupplementary) {
    // Two supplementary characters
    const char32_t input[] = {0x0001F600, 0x0001F601};
    char16_t output[8];
    size_t result = simdutf_convert_utf32_to_utf16(input, 2, output);
    EXPECT_EQ(result, 4);
    EXPECT_EQ(output[0], 0xD83D);
    EXPECT_EQ(output[1], 0xDE00);
    EXPECT_EQ(output[2], 0xD83D);
    EXPECT_EQ(output[3], 0xDE01);
}

TEST(SimdutfConvertUtf32ToUtf16, MixedContent) {
    // "Hello😀"
    const char32_t input[] = {U'H', U'e', U'l', U'l', U'o', 0x0001F600};
    char16_t output[16];
    size_t result = simdutf_convert_utf32_to_utf16(input, 6, output);
    EXPECT_EQ(result, 7); // 5 BMP + 1 surrogate pair (2 units) = 7
    EXPECT_EQ(output[0], u'H');
    EXPECT_EQ(output[4], u'o');
    EXPECT_EQ(output[5], 0xD83D);
    EXPECT_EQ(output[6], 0xDE00);
}

TEST(SimdutfConvertUtf32ToUtf16, LargeInput) {
    std::vector<char32_t> input(1000, U'A');
    std::vector<char16_t> output(1000);
    size_t result = simdutf_convert_utf32_to_utf16(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf32ToUtf16, InvalidSurrogate) {
    // Surrogate code points (U+D800..U+DFFF) are invalid in UTF-32
    const char32_t input[] = {0x0000D800};
    char16_t output[4];
    size_t result = simdutf_convert_utf32_to_utf16(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf32ToUtf16, InvalidCodePoint) {
    // U+110000 is beyond valid Unicode range
    const char32_t input[] = {0x00110000};
    char16_t output[4];
    size_t result = simdutf_convert_utf32_to_utf16(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}
