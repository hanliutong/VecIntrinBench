#include <gtest/gtest.h>
#include <cstring>
#include <vector>
#include <cstdint>

extern const char *simdutf_find_char(const char *start, const char *end, char character);

class FindCharTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(FindCharTest, BasicFind) {
    const char *str = "Hello, World!";
    const char *end = str + strlen(str);
    
    const char *result = simdutf_find_char(str, end, 'W');
    EXPECT_NE(result, end);
    EXPECT_EQ(*result, 'W');
    EXPECT_EQ(result - str, 7);
}

TEST_F(FindCharTest, NotFound) {
    const char *str = "Hello, World!";
    const char *end = str + strlen(str);
    
    const char *result = simdutf_find_char(str, end, 'x');
    EXPECT_EQ(result, end);
}

TEST_F(FindCharTest, EmptyString) {
    const char *str = "";
    const char *end = str;
    
    const char *result = simdutf_find_char(str, end, 'a');
    EXPECT_EQ(result, end);
}

TEST_F(FindCharTest, FirstChar) {
    const char *str = "abcdef";
    const char *end = str + strlen(str);
    
    const char *result = simdutf_find_char(str, end, 'a');
    EXPECT_EQ(result, str);
}

TEST_F(FindCharTest, LastChar) {
    const char *str = "abcdef";
    const char *end = str + strlen(str);
    
    const char *result = simdutf_find_char(str, end, 'f');
    EXPECT_EQ(result, str + 5);
}

TEST_F(FindCharTest, LongString) {
    std::vector<char> data(1024);
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] = 'a' + (i % 26);
    }
    data[500] = 'X';
    
    const char *result = simdutf_find_char(data.data(), data.data() + data.size(), 'X');
    EXPECT_EQ(result - data.data(), 500);
}

TEST_F(FindCharTest, MultipleOccurrences) {
    const char *str = "aabaabaab";
    const char *end = str + strlen(str);
    
    const char *result = simdutf_find_char(str, end, 'b');
    EXPECT_EQ(result - str, 2);
}

TEST_F(FindCharTest, VeryLongString) {
    std::vector<char> data(10000, 'a');
    data[9999] = 'Z';
    
    const char *result = simdutf_find_char(data.data(), data.data() + data.size(), 'Z');
    EXPECT_EQ(result - data.data(), 9999);
}

TEST_F(FindCharTest, NotFoundInLongString) {
    std::vector<char> data(10000, 'a');
    
    const char *result = simdutf_find_char(data.data(), data.data() + data.size(), 'Z');
    EXPECT_EQ(result, data.data() + data.size());
}

TEST_F(FindCharTest, AlignmentTest) {
    std::vector<char> data(128, 'a');
    for (int offset = 1; offset <= 64; ++offset) {
        data[offset] = 'X';
        const char *result = simdutf_find_char(data.data(), data.data() + data.size(), 'X');
        EXPECT_EQ(result - data.data(), offset) << "Failed at offset " << offset;
        data[offset] = 'a';
    }
}
