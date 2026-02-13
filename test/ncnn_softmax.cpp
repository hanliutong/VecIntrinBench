#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <algorithm>

extern void softmax(float* data, int w, int h, int channels, int d, int positive_axis);

inline std::vector<float> RandomData(int total_size)
{
    std::vector<float> data(total_size);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

static void softmax_reference(float* _ptr, int size)
{
    float max = -FLT_MAX;
    for (int i = 0; i < size; i++) max = std::max(max, _ptr[i]);

    float sum = 0.f;
    for (int i = 0; i < size; i++)
    {
        _ptr[i] = expf(_ptr[i] - max);
        sum += _ptr[i];
    }
    for (int i = 0; i < size; i++) _ptr[i] /= sum;
}

static void softmax_reference(float* _ptr, int size, int stride)
{
    float max = -FLT_MAX;
    for (int i = 0; i < size; i++) { max = std::max(max, _ptr[i * stride]); }

    float sum = 0.f;
    for (int i = 0; i < size; i++) { _ptr[i * stride] = expf(_ptr[i * stride] - max); sum += _ptr[i * stride]; }

    for (int i = 0; i < size; i++) { _ptr[i * stride] /= sum; }
}

void SoftmaxReference(float* data, int w, int h, int channels, int d, int positive_axis)
{
    if (channels == 1 && h == 1 && d == 1)    {
        softmax_reference(data, w);
    }
    else if (channels == 1 && d == 1 && positive_axis == 0)
    {
        for (int i = 0; i < w; i++) softmax_reference(data + i, h, w);
    }
    else if (channels == 1 && d == 1 && positive_axis == 1)
    {
        for (int i = 0; i < h; i++) softmax_reference(data + i * w, w);
    }
    else if (d == 1 && positive_axis == 0)
    {
        int size = w * h;
        for (int i = 0; i < size; i++) softmax_reference(data + i, channels, size);
    }
    else if (d == 1 && positive_axis == 1)
    {
        int size = w * h;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < w; i++) { softmax_reference(ptr, h, w); ptr += 1; }
        }
    }
    else if (d == 1 && positive_axis == 2)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * w * h;
            for (int i = 0; i < h; i++) { softmax_reference(ptr, w); ptr += w; }
        }
    }
    else if (positive_axis == 0)
    {
        int size = w * h * d;
        for (int i = 0; i < size; i++) softmax_reference(data + i, channels, size);
    }
    else if (positive_axis == 1)
    {
        int size = w * h * d;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < w * h; i++) { softmax_reference(ptr, d, w * h); ptr += 1; }
        }
    }
    else if (positive_axis == 2)
    {
        for (int q = 0; q < channels; q++)
        {
            for (int i = 0; i < d; i++)
            {
                float* ptr = data + (q * d + i) * h * w;
                for (int j = 0; j < w; j++) { softmax_reference(ptr, h, w); ptr += 1; }
            }
        }
    }
    else if (positive_axis == 3)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * d * w * h;
            for (int i = 0; i < d; i++)
                for (int j = 0; j < h; j++) { softmax_reference(ptr, w); ptr += w; }
        }
    }
}
void TestSoftmax(int w, int h, int d, int c, int axis)
{
    int total = w * h * d * c;
    auto data = RandomData(total);    
    auto test = data;
    auto ref = data;

    softmax(test.data(), w, h, c, d, axis);    
    SoftmaxReference(ref.data(), w, h, c, d, axis);


    auto NearlyEqual = [](float a, float b, float eps = 1e-4f) {
        if (a == b) return true;
        float diff = fabs(a - b);
        if (diff <= eps) return true;
        return diff < eps * std::max(fabs(a), fabs(b));
    };

    for (size_t i = 0; i < data.size(); i++)
    {
        EXPECT_TRUE(NearlyEqual(test[i], ref[i]))
            << "Mismatch at index " << i
            << " got=" << test[i] << " expected=" << ref[i];
    }
}


TEST(SoftmaxTest, Axis0_1D)
{
    TestSoftmax(128, 1, 1, 1, 0);
}

TEST(SoftmaxTest, Axis1_2D)
{
    TestSoftmax(16, 32, 1, 1, 1);
}

TEST(SoftmaxTest, Axis2_3D)
{
    TestSoftmax(8, 8, 4, 1, 2);
}

TEST(SoftmaxTest, Axis3_4D)
{
    TestSoftmax(8, 8, 4, 3, 3);
}

TEST(SoftmaxTest, ChannelsAxis0)
{
    TestSoftmax(4, 4, 4, 8, 0);
}

TEST(SoftmaxTest, ChannelsAxis1)
{
    TestSoftmax(4, 4, 4, 8, 1);
}

TEST(SoftmaxTest, ChannelsAxis2)
{
    TestSoftmax(4, 4, 4, 8, 2);
}

TEST(SoftmaxTest, ChannelsAxis3)
{
    TestSoftmax(4, 4, 4, 8, 3);
}
