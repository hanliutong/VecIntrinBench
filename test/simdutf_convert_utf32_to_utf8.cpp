#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_utf8(const char32_t *buf, size_t len, char *utf8_output);

TEST(SimdutfConvertUtf32ToUtf8, EmptyInput) {
    char output[256];
    size_t result = simdutf_convert_utf32_to_utf8(U"", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf32ToUtf8, PureASCII) {
    const char32_t input[] = {U'H', U'e', U'l', U'l', U'o', U'!'};
    char output[32];
    size_t result = simdutf_convert_utf32_to_utf8(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(memcmp(output, "Hello!", 6), 0);
}

TEST(SimdutfConvertUtf32ToUtf8, OneByteUTF8) {
    // U+0041 (A) -> 0x41 in UTF-8
    const char32_t input[] = {0x0041};
    char output[4];
    size_t result = simdutf_convert_utf32_to_utf8(input, 1, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 'A');
}

TEST(SimdutfConvertUtf32ToUtf8, TwoByteUTF8) {
    // U+00E9 (é) -> 0xC3 0xA9 in UTF-8
    const char32_t input[] = {0x00E9};
    char output[4];
    size_t result = simdutf_convert_utf32_to_utf8(input, 1, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ((uint8_t)output[0], 0xC3);
    EXPECT_EQ((uint8_t)output[1], 0xA9);
}

TEST(SimdutfConvertUtf32ToUtf8, ThreeByteUTF8) {
    // U+4E2D (中) -> 0xE4 0xB8 0xAD in UTF-8
    const char32_t input[] = {0x4E2D};
    char output[4];
    size_t result = simdutf_convert_utf32_to_utf8(input, 1, output);
    EXPECT_EQ(result, 3);
    EXPECT_EQ((uint8_t)output[0], 0xE4);
    EXPECT_EQ((uint8_t)output[1], 0xB8);
    EXPECT_EQ((uint8_t)output[2], 0xAD);
}

TEST(SimdutfConvertUtf32ToUtf8, FourByteUTF8) {
    // U+1F600 (😀) -> 0xF0 0x9F 0x98 0x80 in UTF-8
    const char32_t input[] = {0x1F600};
    char output[8];
    size_t result = simdutf_convert_utf32_to_utf8(input, 1, output);
    EXPECT_EQ(result, 4);
    EXPECT_EQ((uint8_t)output[0], 0xF0);
    EXPECT_EQ((uint8_t)output[1], 0x9F);
    EXPECT_EQ((uint8_t)output[2], 0x98);
    EXPECT_EQ((uint8_t)output[3], 0x80);
}

TEST(SimdutfConvertUtf32ToUtf8, MixedContent) {
    const char32_t input[] = {U'A', 0x00E9, 0x4E2D, 0x1F600};
    char output[16];
    size_t result = simdutf_convert_utf32_to_utf8(input, 4, output);
    EXPECT_EQ(result, 10); // 1 + 2 + 3 + 4 = 10
}

TEST(SimdutfConvertUtf32ToUtf8, LargeInput) {
    std::vector<char32_t> input(1000, U'A');
    std::vector<char> output(2000);
    size_t result = simdutf_convert_utf32_to_utf8(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf32ToUtf8, InvalidCodePoint) {
    // U+110000 is beyond valid Unicode range
    const char32_t input[] = {0x110000};
    char output[8];
    size_t result = simdutf_convert_utf32_to_utf8(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}
