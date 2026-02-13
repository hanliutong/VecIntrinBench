#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_exp(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (5.f - (-5.f)) + (-5.f);
    }
    return data;
}

std::vector<float> UnaryOpExpReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = expf(input[i]);
    }
    return output;
}

void TestUnaryOpExp(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpExpReference(src);
    
    unaryop_exp(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpExpTest, BasicSizes)
{
    TestUnaryOpExp(16);
    TestUnaryOpExp(32);
}

TEST(UnaryOpExpTest, MediumSizes)
{
    TestUnaryOpExp(128);
    TestUnaryOpExp(256);
}

TEST(UnaryOpExpTest, LargeSizes)
{
    TestUnaryOpExp(512);
    TestUnaryOpExp(1024);
}
