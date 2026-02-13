#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_round(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX) * (10.f - (-10.f)) + (-10.f);
    }
    return data;
}

std::vector<float> UnaryOpRoundReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = nearbyintf(input[i]);
    }
    return output;
}

void TestUnaryOpRound(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpRoundReference(src);
    
    unaryop_round(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_FLOAT_EQ(dst[i], expected[i]);
    }
}

TEST(UnaryOpRoundTest, BasicSizes)
{
    TestUnaryOpRound(16);
    TestUnaryOpRound(32);
}

TEST(UnaryOpRoundTest, MediumSizes)
{
    TestUnaryOpRound(128);
    TestUnaryOpRound(256);
}

TEST(UnaryOpRoundTest, LargeSizes)
{
    TestUnaryOpRound(512);
    TestUnaryOpRound(1024);
}
