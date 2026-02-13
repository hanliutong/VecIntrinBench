#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void layernorm(float* ptr, int size, float eps, const float* gamma_data, const float* beta_data);

inline std::vector<float> RandomData(int size)
{
    std::vector<float> data(size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;
    }
    return data;
}

std::vector<float> LayerNormReference(const std::vector<float>& input, float eps, const float* gamma_data, const float* beta_data)
{
    std::vector<float> output = input;
    int size = input.size();
    
    float sum = 0.f;
    for (int i = 0; i < size; i++)
    {
        sum += output[i];
    }
    float mean = sum / size;
    
    float sqsum = 0.f;
    for (int i = 0; i < size; i++)
    {
        float v = output[i] - mean;
        sqsum += v * v;
    }
    
    float var = sqsum / size;
    float a = 1.f / sqrtf(var + eps);
    float b = -mean * a;
    
    if (gamma_data && beta_data)
    {
        for (int i = 0; i < size; i++)
        {
            output[i] = (output[i] * a + b) * gamma_data[i] + beta_data[i];
        }
    }
    else
    {
        for (int i = 0; i < size; i++)
        {
            output[i] = output[i] * a + b;
        }
    }
    
    return output;
}

void TestLayerNorm(int size, bool use_affine)
{
    auto data = RandomData(size);
    std::vector<float> gamma, beta;
    
    const float* gamma_ptr = nullptr;
    const float* beta_ptr = nullptr;
    
    if (use_affine)
    {
        gamma = RandomData(size);
        beta = RandomData(size);
        gamma_ptr = gamma.data();
        beta_ptr = beta.data();
    }
    
    std::vector<float> expected = LayerNormReference(data, 1e-5f, gamma_ptr, beta_ptr);
    
    layernorm(data.data(), size, 1e-5f, gamma_ptr, beta_ptr);
    
    for (size_t i = 0; i < data.size(); ++i)
    {
        EXPECT_NEAR(data[i], expected[i], 1e-4f);
    }
}

TEST(LayerNormTest, WithoutAffine)
{
    TestLayerNorm(128, false);
    TestLayerNorm(127, false);
    TestLayerNorm(256, false);
}

TEST(LayerNormTest, WithAffine)
{
    TestLayerNorm(128, true);
    TestLayerNorm(127, true);
    TestLayerNorm(256, true);
}

TEST(LayerNormTest, SmallSize)
{
    TestLayerNorm(16, false);
    TestLayerNorm(16, true);
    TestLayerNorm(7, false);
    TestLayerNorm(7, true);
}

TEST(LayerNormTest, LargeSize)
{
    TestLayerNorm(512, false);
    TestLayerNorm(512, true);
    TestLayerNorm(1024, false);
    TestLayerNorm(1024, true);
}
