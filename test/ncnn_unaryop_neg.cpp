#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void unaryop_neg(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;
    }
    return data;
}

std::vector<float> UnaryOpNegReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = -input[i];
    }
    return output;
}

void TestUnaryOpNeg(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpNegReference(src);
    
    unaryop_neg(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_FLOAT_EQ(dst[i], expected[i]);
    }
}

TEST(UnaryOpNegTest, BasicSizes)
{
    TestUnaryOpNeg(16);
    TestUnaryOpNeg(17);
    TestUnaryOpNeg(32);
    TestUnaryOpNeg(33);
}

TEST(UnaryOpNegTest, MediumSizes)
{
    TestUnaryOpNeg(128);
    TestUnaryOpNeg(127);
    TestUnaryOpNeg(256);
}

TEST(UnaryOpNegTest, LargeSizes)
{
    TestUnaryOpNeg(512);
    TestUnaryOpNeg(1024);
}
