#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <cstdint>

extern size_t simdutf_utf8_length_from_latin1(const char *buf, size_t len);

TEST(SimdutfUtf8LengthFromLatin1, EmptyInput) {
  const char *input = "";
  size_t result = simdutf_utf8_length_from_latin1(input, 0);
  EXPECT_EQ(result, 0);
}

TEST(SimdutfUtf8LengthFromLatin1, PureASCII) {
  const char *input = "Hello, World!";
  size_t len = 13;
  size_t result = simdutf_utf8_length_from_latin1(input, len);
  EXPECT_EQ(result, 13);
}

TEST(SimdutfUtf8LengthFromLatin1, PureHighBit) {
  std::vector<uint8_t> input(10);
  for (int i = 0; i < 10; i++) {
    input[i] = 0x80 + i;
  }
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 10);
  EXPECT_EQ(result, 20);
}

TEST(SimdutfUtf8LengthFromLatin1, MixedContent) {
  std::vector<uint8_t> input;
  input.push_back(0x48);
  input.push_back(0xe9);
  input.push_back(0x6c);
  input.push_back(0x6c);
  input.push_back(0xf6);
  
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 5);
  EXPECT_EQ(result, 7);
}

TEST(SimdutfUtf8LengthFromLatin1, LargeInput) {
  std::vector<uint8_t> input(1000);
  size_t high_bit_count = 0;
  for (size_t i = 0; i < 1000; i++) {
    input[i] = (i % 3 == 0) ? (0x80 + (i % 128)) : (0x40 + (i % 64));
    if (input[i] & 0x80) {
      high_bit_count++;
    }
  }
  
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 1000);
  EXPECT_EQ(result, 1000 + high_bit_count);
}

TEST(SimdutfUtf8LengthFromLatin1, AllLatin1Range) {
  std::vector<uint8_t> input(256);
  size_t expected = 0;
  for (int i = 0; i < 256; i++) {
    input[i] = i;
    expected += (i < 128) ? 1 : 2;
  }
  
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 256);
  EXPECT_EQ(result, expected);
}

TEST(SimdutfUtf8LengthFromLatin1, UnalignedSize) {
  std::vector<uint8_t> input(17);
  for (int i = 0; i < 17; i++) {
    input[i] = (i % 2 == 0) ? 0x41 : 0xC0;
  }
  
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 17);
  EXPECT_EQ(result, 25);
}

TEST(SimdutfUtf8LengthFromLatin1, Boundary127_128) {
  std::vector<uint8_t> input = {0x7F, 0x80};
  size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), 2);
  EXPECT_EQ(result, 3);
}
