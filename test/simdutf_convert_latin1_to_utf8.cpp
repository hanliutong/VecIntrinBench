#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_latin1_to_utf8(const char *buf, size_t len, char *utf8_output);

TEST(SimdutfConvertLatin1ToUtf8, EmptyInput) {
    char output[256];
    size_t result = simdutf_convert_latin1_to_utf8("", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertLatin1ToUtf8, PureASCII) {
    const char *input = "Hello, World!";
    char output[256];
    size_t result = simdutf_convert_latin1_to_utf8(input, 13, output);
    EXPECT_EQ(result, 13);
    EXPECT_EQ(memcmp(output, "Hello, World!", 13), 0);
}

TEST(SimdutfConvertLatin1ToUtf8, HighBitCharacter) {
    // 0xC0 (Latin1) -> 0xC3 0x80 (UTF-8)
    const char input[] = {(char)0xC0};
    char output[4];
    size_t result = simdutf_convert_latin1_to_utf8(input, 1, output);
    EXPECT_EQ(result, 2);
    EXPECT_EQ((uint8_t)output[0], 0xC3);
    EXPECT_EQ((uint8_t)output[1], 0x80);
}

TEST(SimdutfConvertLatin1ToUtf8, MixedContent) {
    // 'H'(0x48) + 'é'(0xE9) + 'l' + 'l' + 'ö'(0xF6)
    std::vector<char> input = {0x48, (char)0xE9, 0x6C, 0x6C, (char)0xF6};
    char output[16];
    size_t result = simdutf_convert_latin1_to_utf8(input.data(), 5, output);
    EXPECT_EQ(result, 7); // H(1) + é(2) + l(1) + l(1) + ö(2) = 7
}

TEST(SimdutfConvertLatin1ToUtf8, AllHighBit) {
    std::vector<char> input(10);
    for (int i = 0; i < 10; i++) {
        input[i] = (char)(0x80 + i);
    }
    char output[32];
    size_t result = simdutf_convert_latin1_to_utf8(input.data(), 10, output);
    EXPECT_EQ(result, 20); // All high-bit chars need 2 bytes in UTF-8
}

TEST(SimdutfConvertLatin1ToUtf8, LargeInput) {
    std::vector<char> input(1000);
    for (size_t i = 0; i < 1000; i++) {
        input[i] = (i % 2 == 0) ? 'A' : (char)0xC0;
    }
    std::vector<char> output(2000);
    size_t result = simdutf_convert_latin1_to_utf8(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1500); // 500*1 + 500*2 = 1500
}

TEST(SimdutfConvertLatin1ToUtf8, BoundaryASCII) {
    // Test 0x7F (last ASCII) and 0x80 (first high-bit)
    std::vector<char> input = {0x7F, (char)0x80};
    char output[4];
    size_t result = simdutf_convert_latin1_to_utf8(input.data(), 2, output);
    EXPECT_EQ(result, 3); // 0x7F(1) + 0x80(2) = 3
    EXPECT_EQ((uint8_t)output[0], 0x7F);
    EXPECT_EQ((uint8_t)output[1], 0xC2);
    EXPECT_EQ((uint8_t)output[2], 0x80);
}

TEST(SimdutfConvertLatin1ToUtf8, UnalignedSize) {
    std::vector<char> input(17, 'A');
    std::vector<char> output(32);
    size_t result = simdutf_convert_latin1_to_utf8(input.data(), 17, output.data());
    EXPECT_EQ(result, 17);
}
