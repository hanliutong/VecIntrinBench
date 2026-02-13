#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_sqrt(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = float(rand()) / RAND_MAX * 10.f;
    }
    return data;
}

std::vector<float> UnaryOpSqrtReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = sqrtf(input[i]);
    }
    return output;
}

void TestUnaryOpSqrt(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpSqrtReference(src);
    
    unaryop_sqrt(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-5f);
    }
}

TEST(UnaryOpSqrtTest, BasicSizes)
{
    TestUnaryOpSqrt(16);
    TestUnaryOpSqrt(17);
    TestUnaryOpSqrt(32);
}

TEST(UnaryOpSqrtTest, MediumSizes)
{
    TestUnaryOpSqrt(128);
    TestUnaryOpSqrt(256);
}

TEST(UnaryOpSqrtTest, LargeSizes)
{
    TestUnaryOpSqrt(512);
    TestUnaryOpSqrt(1024);
}
