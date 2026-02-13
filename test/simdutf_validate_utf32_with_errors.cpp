#include <gtest/gtest.h>
#include <vector>

enum error_code {
  SUCCESS = 0,
  TOO_LARGE = 5,
  SURROGATE = 6,
};

struct result {
  error_code error;
  size_t count;
  
  result(error_code err, size_t pos) : error(err), count(pos) {}
};

result simdutf_validate_utf32_with_errors(const char32_t *src, size_t len);

TEST(ValidateUtf32WithErrors, ValidUtf32) {
  std::vector<char32_t> input = {U'H', U'e', U'l', U'l', U'o', U' ', U'世', U'界'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, input.size());
}

TEST(ValidateUtf32WithErrors, TooLarge) {
  std::vector<char32_t> input = {U'H', U'e', 0x110000, U'o'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, TOO_LARGE);
  EXPECT_EQ(res.count, 2);
}

TEST(ValidateUtf32WithErrors, Surrogate) {
  std::vector<char32_t> input = {U'H', U'e', 0xD800, U'o'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SURROGATE);
  EXPECT_EQ(res.count, 2);
}

TEST(ValidateUtf32WithErrors, SurrogateHighEnd) {
  std::vector<char32_t> input = {U'H', U'e', 0xDBFF, U'o'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SURROGATE);
  EXPECT_EQ(res.count, 2);
}

TEST(ValidateUtf32WithErrors, SurrogateLowStart) {
  std::vector<char32_t> input = {U'H', U'e', 0xDC00, U'o'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SURROGATE);
  EXPECT_EQ(res.count, 2);
}

TEST(ValidateUtf32WithErrors, SurrogateLowEnd) {
  std::vector<char32_t> input = {U'H', U'e', 0xDFFF, U'o'};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SURROGATE);
  EXPECT_EQ(res.count, 2);
}

TEST(ValidateUtf32WithErrors, EmptyString) {
  result res = simdutf_validate_utf32_with_errors(nullptr, 0);
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, 0);
}

TEST(ValidateUtf32WithErrors, MaxValidCodepoint) {
  std::vector<char32_t> input = {0x10FFFF};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, 1);
}

TEST(ValidateUtf32WithErrors, BoundaryJustBelowSurrogate) {
  std::vector<char32_t> input = {0xD7FF};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, 1);
}

TEST(ValidateUtf32WithErrors, BoundaryJustAboveSurrogate) {
  std::vector<char32_t> input = {0xE000};
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, 1);
}

TEST(ValidateUtf32WithErrors, LongValidUtf32) {
  std::vector<char32_t> input(1000);
  for (size_t i = 0; i < input.size(); i++) {
    input[i] = U'A' + (i % 26);
  }
  result res = simdutf_validate_utf32_with_errors(input.data(), input.size());
  EXPECT_EQ(res.error, SUCCESS);
  EXPECT_EQ(res.count, 1000);
}
