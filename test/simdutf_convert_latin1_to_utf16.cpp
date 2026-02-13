#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_latin1_to_utf16(const char *buf, size_t len, char16_t *utf16_output);

TEST(SimdutfConvertLatin1ToUtf16, EmptyInput) {
    char16_t output[256];
    size_t result = simdutf_convert_latin1_to_utf16("", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertLatin1ToUtf16, PureASCII) {
    const char *input = "Hello!";
    char16_t output[32];
    size_t result = simdutf_convert_latin1_to_utf16(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(output[0], u'H');
    EXPECT_EQ(output[1], u'e');
    EXPECT_EQ(output[5], u'!');
}

TEST(SimdutfConvertLatin1ToUtf16, HighBitCharacter) {
    // 0xC0 (Latin1) -> U+00C0 (UTF-16)
    const char input[] = {(char)0xC0};
    char16_t output[4];
    size_t result = simdutf_convert_latin1_to_utf16(input, 1, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ(output[0], 0x00C0);
}

TEST(SimdutfConvertLatin1ToUtf16, MixedContent) {
    // 'H'(0x48) + 'é'(0xE9) + 'l' + 'l' + 'ö'(0xF6)
    std::vector<char> input = {0x48, (char)0xE9, 0x6C, 0x6C, (char)0xF6};
    char16_t output[16];
    size_t result = simdutf_convert_latin1_to_utf16(input.data(), 5, output);
    EXPECT_EQ(result, 5);
    EXPECT_EQ(output[0], 0x0048);
    EXPECT_EQ(output[1], 0x00E9);
    EXPECT_EQ(output[4], 0x00F6);
}

TEST(SimdutfConvertLatin1ToUtf16, AllLatin1Range) {
    std::vector<char> input(256);
    for (int i = 0; i < 256; i++) {
        input[i] = (char)i;
    }
    std::vector<char16_t> output(256);
    size_t result = simdutf_convert_latin1_to_utf16(input.data(), 256, output.data());
    EXPECT_EQ(result, 256);
    for (int i = 0; i < 256; i++) {
        EXPECT_EQ(output[i], (char16_t)i);
    }
}

TEST(SimdutfConvertLatin1ToUtf16, LargeInput) {
    std::vector<char> input(1000);
    for (size_t i = 0; i < 1000; i++) {
        input[i] = (char)(i % 256);
    }
    std::vector<char16_t> output(1000);
    size_t result = simdutf_convert_latin1_to_utf16(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertLatin1ToUtf16, UnalignedSize) {
    std::vector<char> input(17, 'A');
    std::vector<char16_t> output(32);
    size_t result = simdutf_convert_latin1_to_utf16(input.data(), 17, output.data());
    EXPECT_EQ(result, 17);
}
