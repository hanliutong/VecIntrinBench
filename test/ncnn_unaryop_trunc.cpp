#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_trunc(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (10.f - (-10.f)) + (-10.f);
    }
    return data;
}

std::vector<float> UnaryOpTruncReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = truncf(input[i]);
    }
    return output;
}

void TestUnaryOpTrunc(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpTruncReference(src);
    
    unaryop_trunc(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_FLOAT_EQ(dst[i], expected[i]);
    }
}

TEST(UnaryOpTruncTest, BasicSizes)
{
    TestUnaryOpTrunc(16);
    TestUnaryOpTrunc(32);
}

TEST(UnaryOpTruncTest, MediumSizes)
{
    TestUnaryOpTrunc(128);
    TestUnaryOpTrunc(256);
}

TEST(UnaryOpTruncTest, LargeSizes)
{
    TestUnaryOpTrunc(512);
    TestUnaryOpTrunc(1024);
}
