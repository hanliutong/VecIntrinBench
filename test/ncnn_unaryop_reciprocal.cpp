#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_reciprocal(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = float(rand()) / RAND_MAX * 10.f + 0.1f;
    }
    return data;
}

std::vector<float> UnaryOpReciprocalReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = 1.f / input[i];
    }
    return output;
}

void TestUnaryOpReciprocal(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpReciprocalReference(src);
    
    unaryop_reciprocal(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        // reciprocal uses Newton-Raphson approximation: use relative tolerance 1e-4
        EXPECT_NEAR(dst[i], expected[i], 1e-4f * std::abs(expected[i]));
    }
}

TEST(UnaryOpReciprocalTest, BasicSizes)
{
    TestUnaryOpReciprocal(16);
    TestUnaryOpReciprocal(32);
}

TEST(UnaryOpReciprocalTest, MediumSizes)
{
    TestUnaryOpReciprocal(128);
    TestUnaryOpReciprocal(256);
}

TEST(UnaryOpReciprocalTest, LargeSizes)
{
    TestUnaryOpReciprocal(512);
    TestUnaryOpReciprocal(1024);
}
