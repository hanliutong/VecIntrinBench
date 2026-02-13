#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>

extern void clip(float* data, int channels, int size, float min, float max);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

std::vector<float> ClipReference(const std::vector<float>& input, float min_val, float max_val)
{
    std::vector<float> output = input;
    for (auto& v : output)
    {
        v = std::max(min_val, std::min(v, max_val));
    }
    return output;
}

void TestClip(int w, int h, int d, int c, float min_val, float max_val)
{
    int size = w * h * d;
    auto data = RandomData(c * size);
    std::vector<float> expected = ClipReference(data, min_val, max_val);

    clip(data.data(), c, size, min_val, max_val);

    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_FLOAT_EQ(data[i], expected[i]);
    }
}


TEST(ClipTest, Case0)
{
    TestClip(5, 6, 7, 24, -1.f, 1.f);
    TestClip(7, 8, 9, 12, -1.f, 1.f);
    TestClip(3, 4, 5, 13, -1.f, 1.f);
}

TEST(ClipTest, Case1)
{
    TestClip(5, 7, 1, 24, -1.f, 1.f);
    TestClip(7, 9, 1, 12, -1.f, 1.f);
    TestClip(3, 5, 1, 13, -1.f, 1.f);
}

TEST(ClipTest, Case2)
{
    TestClip(15, 24, 1, 1, -1.f, 1.f);
    TestClip(17, 12, 1, 1, -1.f, 1.f);
    TestClip(19, 15, 1, 1, -1.f, 1.f);
}

TEST(ClipTest, Case3)
{
    TestClip(128, 1, 1, 1, -1.f, 1.f);
    TestClip(124, 1, 1, 1, -1.f, 1.f);
    TestClip(127, 1, 1, 1, -1.f, 1.f);
}
