#include <gtest/gtest.h>
#include <vector>

size_t simdutf_utf8_length_from_utf16le(const char16_t *buf, size_t len);

TEST(simdutf_utf8_length_from_utf16le, empty) {
  EXPECT_EQ(simdutf_utf8_length_from_utf16le(nullptr, 0), 0);
}

TEST(simdutf_utf8_length_from_utf16le, ascii) {
  std::u16string buf = u"Hello";
  EXPECT_EQ(simdutf_utf8_length_from_utf16le(buf.c_str(), buf.size()), 5);
}

TEST(simdutf_utf8_length_from_utf16le, chinese) {
  std::u16string buf = u"你好";
  EXPECT_EQ(simdutf_utf8_length_from_utf16le(buf.c_str(), buf.size()), 6);
}

TEST(simdutf_utf8_length_from_utf16le, mixed) {
  std::u16string buf = u"Hello世界";
  EXPECT_EQ(simdutf_utf8_length_from_utf16le(buf.c_str(), buf.size()), 11);
}

TEST(simdutf_utf8_length_from_utf16le, large) {
  std::u16string buf(1000, u'a');
  EXPECT_EQ(simdutf_utf8_length_from_utf16le(buf.c_str(), buf.size()), 1000);
}
