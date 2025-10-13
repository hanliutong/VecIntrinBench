#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <cmath>

extern void flatten(float* data, float* out_data, int size, int channels);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::vector<float> FlattenReference(const std::vector<float>& input, int size, int channels)
{
    std::vector<float> output(size * channels);
    for (int c = 0; c < channels; c++)
    {
        memcpy(output.data() + c * size, input.data() + c * size, size * sizeof(float));
    }
    return output;
}

void TestFlatten(int size, int channels)
{
    auto input = RandomData(size * channels);
    std::vector<float> output(size * channels);
    std::vector<float> expected = FlattenReference(input, size, channels);

    flatten(input.data(), output.data(), size, channels);
    for (int i = 0; i < size * channels; i++)
    {
        EXPECT_FLOAT_EQ(output[i], expected[i])
            << "Mismatch at index " << i
            << ": got " << output[i]
            << ", expected " << expected[i];
    }
}


TEST(FlattenTest, CaseSet1)
{
    TestFlatten(2 * 3 * 4, 4);
    TestFlatten(3 * 5 * 7, 8);
    TestFlatten(1 * 1 * 1, 16);
    TestFlatten(9 * 10 * 2, 16);
    TestFlatten(1 * 7 * 1, 1);
    TestFlatten(6 * 6 * 6, 15);
}

TEST(FlattenTest, CaseSet2)
{
    TestFlatten(2 * 4, 4);
    TestFlatten(3 * 5, 8);
    TestFlatten(1 * 1, 16);
    TestFlatten(9 * 10, 16);
    TestFlatten(1 * 7, 1);
    TestFlatten(6 * 6, 15);
}

TEST(FlattenTest, CaseSet3)
{
    TestFlatten(13, 13);
    TestFlatten(16, 16);
    TestFlatten(8, 12);
    TestFlatten(8, 2);
    TestFlatten(32, 1);
    TestFlatten(17, 1);
}

