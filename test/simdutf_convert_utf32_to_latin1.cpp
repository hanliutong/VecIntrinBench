#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_latin1(const char32_t *buf, size_t len, char *latin1_output);

TEST(SimdutfConvertUtf32ToLatin1, EmptyInput) {
    char output[256];
    size_t result = simdutf_convert_utf32_to_latin1(U"", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf32ToLatin1, PureASCII) {
    const char32_t input[] = {U'H', U'e', U'l', U'l', U'o', U'!'};
    char output[32];
    size_t result = simdutf_convert_utf32_to_latin1(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(memcmp(output, "Hello!", 6), 0);
}

TEST(SimdutfConvertUtf32ToLatin1, ValidLatin1Range) {
    // U+00C0 (À), U+00E9 (é), U+00FF (ÿ) - all in Latin1 range
    const char32_t input[] = {0x000000C0, 0x000000E9, 0x000000FF};
    char output[8];
    size_t result = simdutf_convert_utf32_to_latin1(input, 3, output);
    EXPECT_EQ(result, 3);
    EXPECT_EQ((uint8_t)output[0], 0xC0);
    EXPECT_EQ((uint8_t)output[1], 0xE9);
    EXPECT_EQ((uint8_t)output[2], 0xFF);
}

TEST(SimdutfConvertUtf32ToLatin1, InvalidOutOfRange) {
    // U+0100 is beyond Latin1 range (0x00-0xFF)
    const char32_t input[] = {0x00000100};
    char output[4];
    size_t result = simdutf_convert_utf32_to_latin1(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf32ToLatin1, MixedValid) {
    const char32_t input[] = {U'H', 0x000000E9, U'l', U'l', 0x000000F6};
    char output[16];
    size_t result = simdutf_convert_utf32_to_latin1(input, 5, output);
    EXPECT_EQ(result, 5);
    EXPECT_EQ(output[0], 'H');
    EXPECT_EQ((uint8_t)output[1], 0xE9);
    EXPECT_EQ((uint8_t)output[4], 0xF6);
}

TEST(SimdutfConvertUtf32ToLatin1, LargeInput) {
    std::vector<char32_t> input(1000);
    for (size_t i = 0; i < 1000; i++) {
        input[i] = (char32_t)(i % 128); // All ASCII
    }
    std::vector<char> output(1000);
    size_t result = simdutf_convert_utf32_to_latin1(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf32ToLatin1, BoundaryValues) {
    // Test boundary: 0x00FF (valid) and 0x0100 (invalid)
    const char32_t input[] = {0x000000FF};
    char output[4];
    size_t result = simdutf_convert_utf32_to_latin1(input, 1, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ((uint8_t)output[0], 0xFF);
}

TEST(SimdutfConvertUtf32ToLatin1, ChineseCharacterFails) {
    // U+4E2D (中) is beyond Latin1 range
    const char32_t input[] = {0x00004E2D};
    char output[4];
    size_t result = simdutf_convert_utf32_to_latin1(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf32ToLatin1, EmojiFails) {
    // U+1F600 (😀) is beyond Latin1 range
    const char32_t input[] = {0x0001F600};
    char output[4];
    size_t result = simdutf_convert_utf32_to_latin1(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}
