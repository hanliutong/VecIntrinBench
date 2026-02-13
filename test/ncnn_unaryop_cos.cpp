#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_cos(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (3.14f - (-3.14f)) + (-3.14f);
    }
    return data;
}

std::vector<float> UnaryOpCosReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = cosf(input[i]);
    }
    return output;
}

void TestUnaryOpCos(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpCosReference(src);
    
    unaryop_cos(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpCosTest, BasicSizes)
{
    TestUnaryOpCos(16);
    TestUnaryOpCos(32);
}

TEST(UnaryOpCosTest, MediumSizes)
{
    TestUnaryOpCos(128);
    TestUnaryOpCos(256);
}

TEST(UnaryOpCosTest, LargeSizes)
{
    TestUnaryOpCos(512);
    TestUnaryOpCos(1024);
}
