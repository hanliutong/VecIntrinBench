#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_log(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (10.f - (0.1f)) + (0.1f);
    }
    return data;
}

std::vector<float> UnaryOpLogReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = logf(input[i]);
    }
    return output;
}

void TestUnaryOpLog(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpLogReference(src);
    
    unaryop_log(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-4f);
    }
}

TEST(UnaryOpLogTest, BasicSizes)
{
    TestUnaryOpLog(16);
    TestUnaryOpLog(32);
}

TEST(UnaryOpLogTest, MediumSizes)
{
    TestUnaryOpLog(128);
    TestUnaryOpLog(256);
}

TEST(UnaryOpLogTest, LargeSizes)
{
    TestUnaryOpLog(512);
    TestUnaryOpLog(1024);
}
