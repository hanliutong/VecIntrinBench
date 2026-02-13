#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_log10(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (10.f - (0.1f)) + (0.1f);
    }
    return data;
}

std::vector<float> UnaryOpLog10Reference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = log10f(input[i]);
    }
    return output;
}

void TestUnaryOpLog10(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpLog10Reference(src);
    
    unaryop_log10(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpLog10Test, BasicSizes)
{
    TestUnaryOpLog10(16);
    TestUnaryOpLog10(32);
}

TEST(UnaryOpLog10Test, MediumSizes)
{
    TestUnaryOpLog10(128);
    TestUnaryOpLog10(256);
}

TEST(UnaryOpLog10Test, LargeSizes)
{
    TestUnaryOpLog10(512);
    TestUnaryOpLog10(1024);
}
