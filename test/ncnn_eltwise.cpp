#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

extern void eltwise(std::vector<float*> data_vec, float* out_data,
                    int channels, int size, int op_type, float* alpha);

#define Operation_PROD 0
#define Operation_SUM 1
#define Operation_MAX 2

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

std::vector<float> EltwiseReference(const std::vector<std::vector<float>>& inputs,
                                    int channels, int size, int op_type, const std::vector<float>& alpha)
{
    int total = channels * size;
    std::vector<float> output(total, 0.f);

    if (op_type == Operation_PROD)
    {
        output = inputs[0];
        for (size_t k = 1; k < inputs.size(); k++)
        {
            for (int i = 0; i < total; i++)
                output[i] *= inputs[k][i];
        }
    }
    else if (op_type == Operation_SUM)
    {
        for (int i = 0; i < total; i++)
        {
            output[i] = 0.f;
            for (size_t k = 0; k < inputs.size(); k++)
                output[i] += inputs[k][i] * alpha[k];
        }
    }
    else if (op_type == Operation_MAX)
    {
        output = inputs[0];
        for (size_t k = 1; k < inputs.size(); k++)
        {
            for (int i = 0; i < total; i++)
                output[i] = std::max(output[i], inputs[k][i]);
        }
    }

    return output;
}

void TestEltwise(int channels, int h, int w, int num_inputs, int op_type, std::vector<float> alpha = {})
{
    int size = h * w;
    int total = channels * size;

    std::vector<std::vector<float>> inputs(num_inputs);
    for (int k = 0; k < num_inputs; k++)
        inputs[k] = RandomData(total);

    std::vector<float*> ptrs(num_inputs);
    for (int k = 0; k < num_inputs; k++)
        ptrs[k] = inputs[k].data();

    if (alpha.empty()) alpha.resize(num_inputs, 1.f);

    std::vector<float> output(total, 0.f);
    eltwise(ptrs, output.data(), channels, size, op_type, alpha.data());

    auto expected = EltwiseReference(inputs, channels, size, op_type, alpha);

    for (int i = 0; i < total; i++)
    {
        EXPECT_NEAR(output[i], expected[i], 1e-5);
    }
}


TEST(EltwiseTest, Case0)
{
    TestEltwise(16, 12, 12, 2, Operation_PROD);
    TestEltwise(16, 12, 12, 2, Operation_SUM, {1.f, 1.f});
    TestEltwise(16, 12, 12, 2, Operation_MAX);

    TestEltwise(15, 11, 24, 2, Operation_PROD);
    TestEltwise(15, 11, 24, 2, Operation_SUM, {0.5f, 2.f});
    TestEltwise(15, 11, 24, 2, Operation_MAX);

    TestEltwise(9, 5, 7, 2, Operation_PROD);
    TestEltwise(9, 5, 7, 2, Operation_SUM, {1.f, -1.f});
    TestEltwise(9, 5, 7, 2, Operation_MAX);
}

TEST(EltwiseTest, Case1)
{
    TestEltwise(15, 11, 16, 3, Operation_PROD);
    TestEltwise(15, 11, 16, 3, Operation_SUM, {1.f, 2.f, 3.f});
    TestEltwise(15, 11, 16, 3, Operation_MAX);
}

TEST(EltwiseTest, Case2)
{
    TestEltwise(7, 3, 5, 4, Operation_PROD);
    TestEltwise(7, 3, 5, 4, Operation_SUM, {0.5f, 0.5f, 0.5f, 0.5f});
    TestEltwise(7, 3, 5, 4, Operation_MAX);
}

TEST(EltwiseTest, Case3)
{
    TestEltwise(12, 4, 16, 5, Operation_PROD);
    TestEltwise(12, 4, 16, 5, Operation_SUM, {1.f, -1.f, 0.5f, 2.f, 3.f});
    TestEltwise(12, 4, 16, 5, Operation_MAX);
}

TEST(EltwiseTest, Case4)
{
    TestEltwise(16, 12, 1, 2, Operation_PROD);
    TestEltwise(11, 24, 1, 2, Operation_SUM, {1.f, 2.f});
    TestEltwise(9, 7, 1, 2, Operation_MAX);
}

TEST(EltwiseTest, Case5)
{
    TestEltwise(15, 16, 1, 3, Operation_PROD);
    TestEltwise(15, 16, 1, 3, Operation_SUM, {0.1f, 0.2f, 0.3f});
    TestEltwise(15, 16, 1, 3, Operation_MAX);
}

TEST(EltwiseTest, Case6)
{
    TestEltwise(7, 5, 1, 4, Operation_PROD);
    TestEltwise(7, 5, 1, 4, Operation_SUM, {1.f, 1.f, 1.f, 1.f});
    TestEltwise(7, 5, 1, 4, Operation_MAX);
}

TEST(EltwiseTest, Case7)
{
    TestEltwise(12, 16, 1, 5, Operation_PROD);
    TestEltwise(12, 16, 1, 5, Operation_SUM, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f});
    TestEltwise(12, 16, 1, 5, Operation_MAX);
}

TEST(EltwiseTest, Case8)
{
    TestEltwise(12, 1, 1, 2, Operation_PROD);
    TestEltwise(24, 1, 1, 2, Operation_SUM, {1.f, 1.f});
    TestEltwise(19, 1, 1, 2, Operation_MAX);
}

TEST(EltwiseTest, Case9)
{
    TestEltwise(36, 1, 1, 3, Operation_PROD);
    TestEltwise(36, 1, 1, 3, Operation_SUM, {1.f, -1.f, 0.5f});
    TestEltwise(36, 1, 1, 3, Operation_MAX);
}

TEST(EltwiseTest, Case10)
{
    TestEltwise(15, 1, 1, 4, Operation_PROD);
    TestEltwise(15, 1, 1, 4, Operation_SUM, {0.1f, 0.2f, 0.3f, 0.4f});
    TestEltwise(15, 1, 1, 4, Operation_MAX);
}

TEST(EltwiseTest, Case11)
{
    TestEltwise(16, 1, 1, 5, Operation_PROD);
    TestEltwise(16, 1, 1, 5, Operation_SUM, {1.f, 1.f, 1.f, 1.f, 1.f});
    TestEltwise(16, 1, 1, 5, Operation_MAX);
}

TEST(EltwiseTest, Case12)
{
    TestEltwise(31, 5 * 3 * 12, 1, 2, Operation_PROD);
    TestEltwise(32, 4 * 5 * 32, 1, 3, Operation_SUM, {0.3f, 0.3f, 0.3f});
    TestEltwise(33, 6 * 7 * 7, 1, 4, Operation_MAX);
}
