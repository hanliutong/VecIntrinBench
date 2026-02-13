#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void unaryop_square(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;
    }
    return data;
}

std::vector<float> UnaryOpSquareReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = input[i] * input[i];
    }
    return output;
}

void TestUnaryOpSquare(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpSquareReference(src);
    
    unaryop_square(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_NEAR(dst[i], expected[i], 1e-5f);
    }
}

TEST(UnaryOpSquareTest, BasicSizes)
{
    TestUnaryOpSquare(16);
    TestUnaryOpSquare(17);
    TestUnaryOpSquare(32);
}

TEST(UnaryOpSquareTest, MediumSizes)
{
    TestUnaryOpSquare(128);
    TestUnaryOpSquare(256);
}

TEST(UnaryOpSquareTest, LargeSizes)
{
    TestUnaryOpSquare(512);
    TestUnaryOpSquare(1024);
}
