#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>

extern void instancenorm(float* data, int channels, int size,
                         float* gamma_data = nullptr, float* beta_data = nullptr,
                         bool affine = false, float eps = 0.001f);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::pair<float, float> CalcMeanVar(const float* data, int size)
{
    float mean = 0.f;
    for (int i = 0; i < size; i++) mean += data[i];
    mean /= size;

    float var = 0.f;
    for (int i = 0; i < size; i++)
    {
        float diff = data[i] - mean;
        var += diff * diff;
    }
    var /= size;

    return {mean, var};
}

std::vector<float> InstanceNormReference(const std::vector<float>& input,
                                         int channels, int size,
                                         const std::vector<float>* gamma = nullptr,
                                         const std::vector<float>* beta = nullptr,
                                         bool affine = false, float eps = 0.001f)
{
    std::vector<float> output = input;
    for (int q = 0; q < channels; q++)
    {
        float* ptr = output.data() + q * size;

        auto [mean, dummy] = CalcMeanVar(ptr, size);
        float sqsum = 0.f;
        for (int i = 0; i < size; i++)
        {
            float tmp = ptr[i] - mean;
            sqsum += tmp * tmp;
        }
        float var = sqsum / size;

        float a, b;
        if (affine)
        {
            float gamma_q = (*gamma)[q];
            float beta_q  = (*beta)[q];
            a = gamma_q / std::sqrt(var + eps);
            b = -mean * a + beta_q;
        }
        else
        {
            a = 1.f / std::sqrt(var + eps);
            b = -mean * a;
        }

        for (int i = 0; i < size; i++)
        {
            ptr[i] = ptr[i] * a + b;
        }
    }
    return output;
}

void TestInstanceNorm(int channels, int size, bool affine = false)
{
    auto data = RandomData(channels * size);
    std::vector<float> gamma, beta;

    if (affine)
    {
        gamma = RandomData(channels);
        beta  = RandomData(channels);
    }

    std::vector<float> expected =
        InstanceNormReference(data, channels, size,
                              affine ? &gamma : nullptr,
                              affine ? &beta : nullptr,
                              affine);

    instancenorm(data.data(), channels, size,
                 affine ? gamma.data() : nullptr,
                 affine ? beta.data()  : nullptr,
                 affine);

    for (size_t i = 0; i < data.size(); i++)
    {
        EXPECT_NEAR(data[i], expected[i], 1e-4)
            << "Mismatch at index " << i;
    }
}


TEST(InstanceNormTest, NoAffine_1D)
{
    TestInstanceNorm(4, 16, false);
    TestInstanceNorm(8, 32, false);
    TestInstanceNorm(16, 64, false);
}

TEST(InstanceNormTest, NoAffine_2D)
{
    TestInstanceNorm(3, 15 * 24, false);
    TestInstanceNorm(5, 12 * 12, false);
}

TEST(InstanceNormTest, WithAffine_1D)
{
    TestInstanceNorm(4, 16, true);
    TestInstanceNorm(8, 32, true);
}

TEST(InstanceNormTest, WithAffine_2D)
{
    TestInstanceNorm(3, 15 * 24, true);
    TestInstanceNorm(5, 12 * 12, true);
}
