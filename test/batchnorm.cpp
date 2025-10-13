#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void batchnorm(float* data, float* a_data, float* b_data, int channels, int h, int w);

inline std::vector<float> RandomData(int channels, int h, int w)
{
    std::vector<float> data(channels * h * w);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::vector<float> RandomAB(int size)
{
    std::vector<float> ab(size);
    for (auto& v : ab)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 2.f;    }
    return ab;
}

std::vector<float> BatchNormReference(const std::vector<float>& input,
                                      const std::vector<float>& a_data,
                                      const std::vector<float>& b_data,
                                      int channels, int h, int w)
{
    std::vector<float> output = input;

    if (channels == 1 && h == 1)
    {
        for (int i = 0; i < w; i++)
        {
            output[i] = b_data[i] * output[i] + a_data[i];
        }
    }
    else if (channels == 1)
    {
        for (int i = 0; i < h; i++)
        {
            float a = a_data[i];
            float b = b_data[i];
            for (int j = 0; j < w; j++)
            {
                output[i * w + j] = b * output[i * w + j] + a;
            }
        }
    }
    else
    {
        int size = w * h;
        for (int q = 0; q < channels; q++)
        {
            float a = a_data[q];
            float b = b_data[q];
            for (int i = 0; i < size; i++)
            {
                output[q * size + i] = b * output[q * size + i] + a;
            }
        }
    }

    return output;
}

void TestBatchNorm(int w, int h, int channels)
{
    auto data = RandomData(channels, h, w);

    std::vector<float> a_data(channels == 1 ? h : channels);
    std::vector<float> b_data(channels == 1 ? h : channels);

    a_data = RandomAB(a_data.size());
    b_data = RandomAB(b_data.size());

    std::vector<float> expected = BatchNormReference(data, a_data, b_data, channels, h, w);

    batchnorm(data.data(), a_data.data(), b_data.data(), channels, h, w);
    auto NearlyEqual = [](float a, float b, float epsilon) {
        if (a == b) return true;
        float diff = fabs(a - b);
        if (diff <= epsilon) return true;
        return diff < epsilon * std::max(fabs(a), fabs(b));
    };
    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_TRUE(NearlyEqual(data[i], expected[i], 0.001f))
            << "Mismatch at index " << i
            << ": got " << data[i] << ", expected " << expected[i];
    }
}

TEST(BatchNormTest, Case1){
    TestBatchNorm(5, 7, 24);
    TestBatchNorm(5, 7, 24);
    TestBatchNorm(7, 9, 12);
    TestBatchNorm(7, 9, 12);
    TestBatchNorm(3, 5, 13);
    TestBatchNorm(3, 5, 13);
    TestBatchNorm(3, 5, 16);
    TestBatchNorm(3, 5, 32);
}

TEST(BatchNormTest, Case2){
    TestBatchNorm(15, 24, 1);
    TestBatchNorm(15, 24, 1);
    TestBatchNorm(17, 12, 1);
    TestBatchNorm(17, 12, 1);
    TestBatchNorm(19, 15, 1);
    TestBatchNorm(19, 15, 1);
    TestBatchNorm(128, 16, 1);
    TestBatchNorm(16, 128, 1);
}

TEST(BatchNormTest, Case3){
    TestBatchNorm(128, 1, 1);
    TestBatchNorm(128, 1, 1);
    TestBatchNorm(124, 1, 1);
    TestBatchNorm(124, 1, 1);
    TestBatchNorm(127, 1, 1);
    TestBatchNorm(127, 1, 1);
}
