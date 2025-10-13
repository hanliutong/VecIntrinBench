#include <gtest/gtest.h>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

extern void absval(float* data, int channels, int size);

inline std::vector<float> RandomData(int channels, int size)
{
    std::vector<float> data(channels * size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

std::vector<float> AbsValReference(const std::vector<float>& input)
{
    std::vector<float> output = input;
    for (auto& v : output)
    {
        v = std::fabs(v);
    }
    return output;
}

void TestAbsVal(int channels, int size)
{
    auto data = RandomData(channels, size);
    std::vector<float> expected = AbsValReference(data);

    absval(data.data(), channels, size);

    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_FLOAT_EQ(data[i], expected[i]);
    }
}

TEST(AbsValTest, Channels1D)
{
    TestAbsVal(1, 128);
    TestAbsVal(1, 124);
    TestAbsVal(1, 127);
}

TEST(AbsValTest, Channels2D)
{
    TestAbsVal(15, 24);
    TestAbsVal(17, 12);
    TestAbsVal(19, 15);
}

TEST(AbsValTest, Channels3D)
{
    TestAbsVal(5, 7 * 24);
    TestAbsVal(7, 9 * 12);
    TestAbsVal(3, 5 * 13);
}

TEST(AbsValTest, Channels4D)
{
    TestAbsVal(24, 5 * 6 * 7);
    TestAbsVal(12, 7 * 8 * 9);
    TestAbsVal(13, 3 * 4 * 5);
}

