#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf8_to_latin1(const char *buf, size_t len, char *latin1_output);

TEST(SimdutfConvertUtf8ToLatin1, EmptyInput) {
    char output[256];
    size_t result = simdutf_convert_utf8_to_latin1("", 0, output);
    EXPECT_EQ(result, 0);
}

TEST(SimdutfConvertUtf8ToLatin1, PureASCII) {
    const char *input = "Hello!";
    char output[32];
    size_t result = simdutf_convert_utf8_to_latin1(input, 6, output);
    EXPECT_EQ(result, 6);
    EXPECT_EQ(memcmp(output, "Hello!", 6), 0);
}

TEST(SimdutfConvertUtf8ToLatin1, TwoByteInRange) {
    // 0xC3 0xA9 (UTF-8) -> 0xE9 (é in Latin1)
    const char input[] = {(char)0xC3, (char)0xA9};
    char output[4];
    size_t result = simdutf_convert_utf8_to_latin1(input, 2, output);
    EXPECT_EQ(result, 1);
    EXPECT_EQ((uint8_t)output[0], 0xE9);
}

TEST(SimdutfConvertUtf8ToLatin1, TwoByteOutOfRange) {
    // 0xC4 0x80 (UTF-8) -> U+0100 which is beyond Latin1 (0x00-0xFF)
    const char input[] = {(char)0xC4, (char)0x80};
    char output[4];
    size_t result = simdutf_convert_utf8_to_latin1(input, 2, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToLatin1, MixedContent) {
    // "Héllo" in UTF-8: H + é(0xC3 0xA9) + l + l + o
    const char input[] = {0x48, (char)0xC3, (char)0xA9, 0x6C, 0x6C, 0x6F};
    char output[16];
    size_t result = simdutf_convert_utf8_to_latin1(input, 6, output);
    EXPECT_EQ(result, 5);
    EXPECT_EQ(output[0], 'H');
    EXPECT_EQ((uint8_t)output[1], 0xE9);
    EXPECT_EQ(output[4], 'o');
}

TEST(SimdutfConvertUtf8ToLatin1, LargeInput) {
    std::string input(1000, 'A');
    std::vector<char> output(1000);
    size_t result = simdutf_convert_utf8_to_latin1(input.data(), 1000, output.data());
    EXPECT_EQ(result, 1000);
}

TEST(SimdutfConvertUtf8ToLatin1, ThreeByteFails) {
    // Three-byte UTF-8 sequence (U+4E2D 中) is beyond Latin1
    const char input[] = {(char)0xE4, (char)0xB8, (char)0xAD};
    char output[4];
    size_t result = simdutf_convert_utf8_to_latin1(input, 3, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToLatin1, InvalidSequence) {
    // Invalid UTF-8 continuation byte without leading byte
    const char input[] = {(char)0x80};
    char output[4];
    size_t result = simdutf_convert_utf8_to_latin1(input, 1, output);
    EXPECT_EQ(result, 0); // Error
}

TEST(SimdutfConvertUtf8ToLatin1, AllLatin1Range) {
    // Test all Latin1 characters encoded in UTF-8
    std::vector<char> input;
    std::vector<char> expected;
    for (int i = 0; i < 256; i++) {
        if (i < 0x80) {
            input.push_back((char)i);
        } else {
            input.push_back((char)(0xC0 | (i >> 6)));
            input.push_back((char)(0x80 | (i & 0x3F)));
        }
        expected.push_back((char)i);
    }
    std::vector<char> output(256);
    size_t result = simdutf_convert_utf8_to_latin1(input.data(), input.size(), output.data());
    EXPECT_EQ(result, 256);
    EXPECT_EQ(memcmp(output.data(), expected.data(), 256), 0);
}
