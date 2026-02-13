#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

extern const char16_t *simdutf_find_char16(const char16_t *start, const char16_t *end, char16_t character);

class FindChar16Test : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(FindChar16Test, BasicFind) {
    const char16_t str[] = u"Hello, World!";
    const char16_t *end = str + 13;
    
    const char16_t *result = simdutf_find_char16(str, end, u'W');
    EXPECT_NE(result, end);
    EXPECT_EQ(*result, u'W');
    EXPECT_EQ(result - str, 7);
}

TEST_F(FindChar16Test, NotFound) {
    const char16_t str[] = u"Hello, World!";
    const char16_t *end = str + 13;
    
    const char16_t *result = simdutf_find_char16(str, end, u'x');
    EXPECT_EQ(result, end);
}

TEST_F(FindChar16Test, EmptyString) {
    const char16_t *str = u"";
    const char16_t *end = str;
    
    const char16_t *result = simdutf_find_char16(str, end, u'a');
    EXPECT_EQ(result, end);
}

TEST_F(FindChar16Test, FirstChar) {
    const char16_t str[] = u"abcdef";
    const char16_t *end = str + 6;
    
    const char16_t *result = simdutf_find_char16(str, end, u'a');
    EXPECT_EQ(result, str);
}

TEST_F(FindChar16Test, LastChar) {
    const char16_t str[] = u"abcdef";
    const char16_t *end = str + 6;
    
    const char16_t *result = simdutf_find_char16(str, end, u'f');
    EXPECT_EQ(result, str + 5);
}

TEST_F(FindChar16Test, LongString) {
    std::vector<char16_t> data(1024);
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = u'a' + (i % 26);
    }
    data[500] = u'X';
    
    const char16_t *result = simdutf_find_char16(data.data(), data.data() + data.size(), u'X');
    EXPECT_EQ(result - data.data(), 500);
}

TEST_F(FindChar16Test, MultipleOccurrences) {
    const char16_t str[] = u"aabaabaab";
    const char16_t *end = str + 9;
    
    const char16_t *result = simdutf_find_char16(str, end, u'b');
    EXPECT_EQ(result - str, 2);
}

TEST_F(FindChar16Test, VeryLongString) {
    std::vector<char16_t> data(10000, u'a');
    data[9999] = u'Z';
    
    const char16_t *result = simdutf_find_char16(data.data(), data.data() + data.size(), u'Z');
    EXPECT_EQ(result - data.data(), 9999);
}

TEST_F(FindChar16Test, NotFoundInLongString) {
    std::vector<char16_t> data(10000, u'a');
    
    const char16_t *result = simdutf_find_char16(data.data(), data.data() + data.size(), u'Z');
    EXPECT_EQ(result, data.data() + data.size());
}

TEST_F(FindChar16Test, AlignmentTest) {
    std::vector<char16_t> data(128, u'a');
    for (int offset = 1; offset <= 64; ++offset) {
        data[offset] = u'X';
        const char16_t *result = simdutf_find_char16(data.data(), data.data() + data.size(), u'X');
        EXPECT_EQ(result - data.data(), offset) << "Failed at offset " << offset;
        data[offset] = u'a';
    }
}

TEST_F(FindChar16Test, UnicodeCharacters) {
    const char16_t str[] = u"测试中文字符";
    const char16_t *end = str + 6;
    
    const char16_t *result = simdutf_find_char16(str, end, u'中');
    EXPECT_NE(result, end);
    EXPECT_EQ(*result, u'中');
}
