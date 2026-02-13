#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_rsqrt(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = float(rand()) / RAND_MAX * 10.f + 0.1f;
    }
    return data;
}

std::vector<float> UnaryOpRsqrtReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = 1.f / sqrtf(input[i]);
    }
    return output;
}

void TestUnaryOpRsqrt(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpRsqrtReference(src);
    
    unaryop_rsqrt(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpRsqrtTest, BasicSizes)
{
    TestUnaryOpRsqrt(16);
    TestUnaryOpRsqrt(17);
    TestUnaryOpRsqrt(32);
}

TEST(UnaryOpRsqrtTest, MediumSizes)
{
    TestUnaryOpRsqrt(128);
    TestUnaryOpRsqrt(256);
}

TEST(UnaryOpRsqrtTest, LargeSizes)
{
    TestUnaryOpRsqrt(512);
    TestUnaryOpRsqrt(1024);
}
