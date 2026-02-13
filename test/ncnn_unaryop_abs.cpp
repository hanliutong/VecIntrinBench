#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_abs(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;
    }
    return data;
}

std::vector<float> UnaryOpAbsReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = fabsf(input[i]);
    }
    return output;
}

void TestUnaryOpAbs(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpAbsReference(src);
    
    unaryop_abs(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-6f);
    }
}

TEST(UnaryOpAbsTest, BasicSizes)
{
    TestUnaryOpAbs(16);
    TestUnaryOpAbs(17);
    TestUnaryOpAbs(32);
    TestUnaryOpAbs(33);
}

TEST(UnaryOpAbsTest, MediumSizes)
{
    TestUnaryOpAbs(128);
    TestUnaryOpAbs(127);
    TestUnaryOpAbs(256);
    TestUnaryOpAbs(255);
}

TEST(UnaryOpAbsTest, LargeSizes)
{
    TestUnaryOpAbs(512);
    TestUnaryOpAbs(1024);
    TestUnaryOpAbs(1025);
}

TEST(UnaryOpAbsTest, SmallSizes)
{
    TestUnaryOpAbs(1);
    TestUnaryOpAbs(7);
    TestUnaryOpAbs(15);
}
