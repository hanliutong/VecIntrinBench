#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_tanh(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (5.f - (-5.f)) + (-5.f);
    }
    return data;
}

std::vector<float> UnaryOpTanhReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = tanhf(input[i]);
    }
    return output;
}

void TestUnaryOpTanh(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpTanhReference(src);
    
    unaryop_tanh(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpTanhTest, BasicSizes)
{
    TestUnaryOpTanh(16);
    TestUnaryOpTanh(32);
}

TEST(UnaryOpTanhTest, MediumSizes)
{
    TestUnaryOpTanh(128);
    TestUnaryOpTanh(256);
}

TEST(UnaryOpTanhTest, LargeSizes)
{
    TestUnaryOpTanh(512);
    TestUnaryOpTanh(1024);
}
