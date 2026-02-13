#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

extern void bias(float* data, float* bias_data, int channels, int size);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::vector<float> RandomBias(int channels)
{
    std::vector<float> bias(channels);
    for (auto& v : bias)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 2.f;    }
    return bias;
}

std::vector<float> BiasReference(const std::vector<float>& input, const std::vector<float>& bias_data, int channels, int size)
{
    std::vector<float> output = input;
    for (int c = 0; c < channels; c++)
    {
        for (int i = 0; i < size; i++)
        {
            output[c * size + i] += bias_data[c];
        }
    }
    return output;
}

void TestBias(int w, int h, int d, int c)
{
    int size = w * h * d;
    auto data = RandomData(c * size);
    auto bias_data = RandomBias(c);

    std::vector<float> expected = BiasReference(data, bias_data, c, size);

    bias(data.data(), bias_data.data(), c, size);

    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_FLOAT_EQ(data[i], expected[i]);
    }
}


TEST(BiasTest, Case0){
    TestBias(5, 6, 7, 24);
    TestBias(7, 8, 9, 12);
    TestBias(3, 4, 5, 13);
}

TEST(BiasTest, Case1){
    TestBias(5, 7, 1, 24);
    TestBias(7, 9, 1, 12);
    TestBias(3, 5, 1, 13);
}
