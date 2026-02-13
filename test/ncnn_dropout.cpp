#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

extern void dropout(float* data, int channels, int size, float scale);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

std::vector<float> DropoutReference(const std::vector<float>& input, float scale)
{
    std::vector<float> output = input;
    for (auto& v : output)
    {
        v *= scale;
    }
    return output;
}

void TestDropout(int w, int h, int d, int c, float scale)
{
    int size = w * h * d;
    auto data = RandomData(c * size);
    std::vector<float> expected = DropoutReference(data, scale);

    dropout(data.data(), c, size, scale);

    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_FLOAT_EQ(data[i], expected[i]);
    }
}


TEST(DropoutTest, Case0)
{
    TestDropout(5, 7, 1, 24, 1.f);
    TestDropout(5, 7, 1, 24, 0.2f);
    TestDropout(7, 9, 1, 12, 1.f);
    TestDropout(7, 9, 1, 12, 0.3f);
    TestDropout(3, 5, 1, 13, 1.f);
    TestDropout(3, 5, 1, 13, 0.5f);
}

TEST(DropoutTest, Case1)
{
    TestDropout(15, 24, 1, 1, 1.f);
    TestDropout(15, 24, 1, 1, 0.6f);
    TestDropout(19, 12, 1, 1, 1.f);
    TestDropout(19, 12, 1, 1, 0.4f);
    TestDropout(17, 15, 1, 1, 1.f);
    TestDropout(17, 15, 1, 1, 0.7f);
}

TEST(DropoutTest, Case2)
{
    TestDropout(128, 1, 1, 1, 1.f);
    TestDropout(128, 1, 1, 1, 0.4f);
    TestDropout(124, 1, 1, 1, 1.f);
    TestDropout(124, 1, 1, 1, 0.1f);
    TestDropout(127, 1, 1, 1, 1.f);
    TestDropout(127, 1, 1, 1, 0.5f);
}
