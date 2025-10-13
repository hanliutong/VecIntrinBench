#include <gtest/gtest.h>
#include <vector>
#include <random>

extern void prelu(float* data, float* slope_data, int channels, int size, int num_slope);

inline std::vector<float> RandomData(int channels, int size)
{
    std::vector<float> data(channels * size);
    std::mt19937 gen(777);
    std::uniform_real_distribution<float> dist(-1.2f, 1.2f);

    for (auto& v : data) v = dist(gen);
    return data;
}

std::vector<float> RandomSlope(int num_slope)
{
    std::vector<float> slope(num_slope);
    std::mt19937 gen(123);
    std::uniform_real_distribution<float> dist(-0.5f, 0.5f);

    for (auto& v : slope) v = dist(gen);
    return slope;
}

std::vector<float> PReLUReference(const std::vector<float>& input,
                                  const std::vector<float>& slope,
                                  int channels, int size, int num_slope)
{
    std::vector<float> output(input.size());
    for (int q = 0; q < channels; q++)
    {
        float s = (num_slope == 1) ? slope[0] : slope[q];
        const float* inptr = input.data() + q * size;
        float* outptr = output.data() + q * size;

        for (int i = 0; i < size; i++)
        {
            float v = inptr[i];
            outptr[i] = v > 0 ? v : v * s;
        }
    }
    return output;
}


void TestPReLU(int channels, int size, int num_slope)
{
    auto data = RandomData(channels, size);
    auto slope = RandomSlope(num_slope);

    auto expected = PReLUReference(data, slope, channels, size, num_slope);

    prelu(data.data(), slope.data(), channels, size, num_slope);

    for (size_t i = 0; i < data.size(); i++)
    {
        EXPECT_FLOAT_EQ(data[i], expected[i]);
    }
}


TEST(PReLUTest, Case0){
    TestPReLU(24, 5 * 7, 24);
    TestPReLU(24, 5 * 7, 1);
    TestPReLU(32, 5 * 7, 32);
    TestPReLU(32, 5 * 7, 1);
    TestPReLU(12, 7 * 9, 12);
    TestPReLU(12, 7 * 9, 1);
    TestPReLU(13, 3 * 5, 13);
    TestPReLU(13, 3 * 5, 1);
}

TEST(PReLUTest, Case1){
    TestPReLU(1, 15 * 24, 24);
    TestPReLU(1, 15 * 24, 1);
    TestPReLU(1, 15 * 32, 32);
    TestPReLU(1, 15 * 32, 1);
    TestPReLU(1, 17 * 12, 12);
    TestPReLU(1, 17 * 12, 1);
    TestPReLU(1, 19 * 15, 15);
    TestPReLU(1, 19 * 15, 1);
}

TEST(PReLUTest, Case2){
    TestPReLU(1, 128, 128);
    TestPReLU(1, 128, 1);
    TestPReLU(1, 124, 124);
    TestPReLU(1, 124, 1);
    TestPReLU(1, 120, 120);
    TestPReLU(1, 120, 1);
    TestPReLU(1, 127, 127);
    TestPReLU(1, 127, 1);
}
