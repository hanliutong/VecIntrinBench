#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_sin(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (3.14f - (-3.14f)) + (-3.14f);
    }
    return data;
}

std::vector<float> UnaryOpSinReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = sinf(input[i]);
    }
    return output;
}

void TestUnaryOpSin(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpSinReference(src);
    
    unaryop_sin(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpSinTest, BasicSizes)
{
    TestUnaryOpSin(16);
    TestUnaryOpSin(32);
}

TEST(UnaryOpSinTest, MediumSizes)
{
    TestUnaryOpSin(128);
    TestUnaryOpSin(256);
}

TEST(UnaryOpSinTest, LargeSizes)
{
    TestUnaryOpSin(512);
    TestUnaryOpSin(1024);
}
