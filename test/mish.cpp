#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

extern void mish(float* data, int channels, int size);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline float mish_scalar(float x)
{
    return x * std::tanh(std::log1p(std::exp(x)));
}

std::vector<float> MishReference(const std::vector<float>& input)
{
    std::vector<float> output = input;
    for (auto& v : output)
    {
        v = mish_scalar(v);
    }
    return output;
}

void TestMish(int w, int h, int d, int c)
{
    int size = w * h * d;
    auto data = RandomData(c * size);
    std::vector<float> expected = MishReference(data);

    mish(data.data(), c, size);

    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_NEAR(data[i], expected[i], 1e-5);
    }
}


TEST(MishTest, Case0){
    TestMish(5, 6, 7, 24);
    TestMish(7, 8, 9, 12);
    TestMish(3, 4, 5, 13);
}

TEST(MishTest, Case1){
    TestMish(5, 7, 1, 24);
    TestMish(7, 9, 1, 12);
    TestMish(3, 5, 1, 13);
}

TEST(MishTest, Case2){
    TestMish(15, 24, 1, 1);    TestMish(17, 12, 1, 1);    TestMish(19, 15, 1, 1);}

TEST(MishTest, Case3){
    TestMish(128, 1, 1, 1);
    TestMish(124, 1, 1, 1);
    TestMish(127, 1, 1, 1);
}
