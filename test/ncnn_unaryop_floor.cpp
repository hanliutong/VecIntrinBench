#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void unaryop_floor(const float* src, float* dst, int size);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 20.f;
    }
    return data;
}

std::vector<float> UnaryOpFloorReference(const std::vector<float>& input)
{
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); i++)
    {
        output[i] = floorf(input[i]);
    }
    return output;
}

void TestUnaryOpFloor(int size)
{
    auto src = RandomData(size);
    std::vector<float> dst(size);
    std::vector<float> expected = UnaryOpFloorReference(src);
    
    unaryop_floor(src.data(), dst.data(), size);
    
    for (size_t i = 0; i < dst.size(); ++i)
    {
        EXPECT_FLOAT_EQ(dst[i], expected[i]);
    }
}

TEST(UnaryOpFloorTest, BasicSizes)
{
    TestUnaryOpFloor(16);
    TestUnaryOpFloor(32);
}

TEST(UnaryOpFloorTest, MediumSizes)
{
    TestUnaryOpFloor(128);
    TestUnaryOpFloor(256);
}

TEST(UnaryOpFloorTest, LargeSizes)
{
    TestUnaryOpFloor(512);
    TestUnaryOpFloor(1024);
}
