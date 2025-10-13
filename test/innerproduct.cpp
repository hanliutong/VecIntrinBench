#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void innerproduct(float* in_data, float* weight_data, float* bias_data,
                         float* out_data, int num_output, int size);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::vector<float> InnerProductReference(const std::vector<float>& input,
                                                const std::vector<float>& weight,
                                                const std::vector<float>& bias,
                                                int num_output, int size)
{
    std::vector<float> output(num_output, 0.f);
    for (int p = 0; p < num_output; p++)
    {
        float sum = bias[p];
        for (int i = 0; i < size; i++)
        {
            sum += input[i] * weight[p * size + i];
        }
        output[p] = sum;
    }
    return output;
}

void TestInnerProduct(int num_output, int size)
{
    auto input = RandomData(size);
    auto weight = RandomData(num_output * size);
    auto bias = RandomData(num_output);
    std::vector<float> output(num_output, 0.f);

    std::vector<float> expected = InnerProductReference(input, weight, bias, num_output, size);

    innerproduct(input.data(), weight.data(), bias.data(), output.data(), num_output, size);

    for (int i = 0; i < num_output; i++)
    {
        EXPECT_NEAR(output[i], expected[i], 1e-3f)
            << "Mismatch at output[" << i << "]: got " << output[i]
            << ", expected " << expected[i];
    }
}


TEST(InnerProductTest, Small)
{
    TestInnerProduct(4, 8);
    TestInnerProduct(8, 16);
}

TEST(InnerProductTest, Medium)
{
    TestInnerProduct(32, 64);
    TestInnerProduct(64, 128);
}

TEST(InnerProductTest, Large)
{
    TestInnerProduct(128, 256);
    TestInnerProduct(256, 512);
}

TEST(InnerProductTest, UnevenShape)
{
    TestInnerProduct(7, 13);
    TestInnerProduct(15, 9);
    TestInnerProduct(3, 17);
}
