#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_ceil(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (10.f - (-10.f)) + (-10.f);
    }
    return data;
}

std::vector<float> UnaryOpCeilReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = ceilf(input[i]);
    }
    return output;
}

void TestUnaryOpCeil(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpCeilReference(src);
    
    unaryop_ceil(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_FLOAT_EQ(dst[i], expected[i]);
    }
}

TEST(UnaryOpCeilTest, BasicSizes)
{
    TestUnaryOpCeil(16);
    TestUnaryOpCeil(32);
}

TEST(UnaryOpCeilTest, MediumSizes)
{
    TestUnaryOpCeil(128);
    TestUnaryOpCeil(256);
}

TEST(UnaryOpCeilTest, LargeSizes)
{
    TestUnaryOpCeil(512);
    TestUnaryOpCeil(1024);
}
