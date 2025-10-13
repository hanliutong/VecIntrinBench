#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <cstring>

enum
{
    PoolMethod_MAX = 0,
    PoolMethod_AVE = 1
};

extern void pooling(float* data, float* out_data, int w, int h, int channels,
                    int kernel_w, int kernel_h, int stride_w, int stride_h, int pooling_type);


inline std::vector<float> RandomDataPacked(int total)
{
    std::vector<float> data(total);
    for (int i = 0; i < total; i++)
        data[i] = static_cast<float>(i % 97) / 10.0f;    return data;
}

std::vector<float> PoolingReference(const std::vector<float>& input,
                                    int w, int h, int channels,
                                    int kernel_w, int kernel_h, int stride_w, int stride_h,
                                    int pooling_type, int elempack = 4)
{
    int outw = (w - kernel_w) / stride_w + 1;
    int outh = (h - kernel_h) / stride_h + 1;

    std::vector<float> output(outw * outh * channels * elempack, 0.f);

    for (int c = 0; c < channels; c++)
    {
        for (int ep = 0; ep < elempack; ep++)
        {
            const float* in_ptr = input.data() + (c * w * h * elempack + ep);
            float* out_ptr = output.data() + (c * outw * outh * elempack + ep);

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    float res = (pooling_type == PoolMethod_MAX) ? -FLT_MAX : 0.f;

                    for (int ki = 0; ki < kernel_h; ki++)
                    {
                        for (int kj = 0; kj < kernel_w; kj++)
                        {
                            int ih = i * stride_h + ki;
                            int iw = j * stride_w + kj;
                            float val = in_ptr[(ih * w + iw) * elempack];
                            if (pooling_type == PoolMethod_MAX)
                                res = std::max(res, val);
                            else
                                res += val;
                        }
                    }

                    if (pooling_type == PoolMethod_AVE)
                        res /= (kernel_h * kernel_w);

                    out_ptr[(i * outw + j) * elempack] = res;
                }
            }
        }
    }
    return output;
}


void TestPooling(int w, int h, int channels,
                 int kernel_w, int kernel_h, int stride_w, int stride_h, int pooling_type)
{
    constexpr int elempack = 4;
    int input_size = w * h * channels * elempack;
    int outw = (w - kernel_w) / stride_w + 1;
    int outh = (h - kernel_h) / stride_h + 1;
    int output_size = outw * outh * channels * elempack;

    auto input = RandomDataPacked(input_size);
    std::vector<float> output(output_size, 0.f);
    std::vector<float> reference = PoolingReference(input, w, h, channels, kernel_w, kernel_h, stride_w, stride_h, pooling_type, elempack);

    pooling(input.data(), output.data(), w, h, channels, kernel_w, kernel_h, stride_w, stride_h, pooling_type);

    for (int i = 0; i < output_size; i++)
    {
        ASSERT_NEAR(output[i], reference[i], 1e-4)
            << "Mismatch at idx=" << i
            << " got=" << output[i]
            << " ref=" << reference[i]
            << "  (shape: " << w << "x" << h << "x" << channels
            << ", kernel=" << kernel_w << "x" << kernel_h
            << ", stride=" << stride_w << "x" << stride_h
            << ", pooling_type=" << pooling_type << ")";
    }
}


TEST(PoolingTest, Small)
{
    TestPooling(8, 8, 2, 2, 2, 2, 2, PoolMethod_MAX);
    TestPooling(8, 8, 2, 3, 3, 1, 1, PoolMethod_AVE);
}

TEST(PoolingTest, Medium)
{
    TestPooling(16, 16, 4, 2, 2, 2, 2, PoolMethod_MAX);
    TestPooling(16, 16, 4, 3, 3, 1, 1, PoolMethod_AVE);
}

TEST(PoolingTest, Large)
{
    TestPooling(32, 32, 8, 3, 3, 2, 2, PoolMethod_MAX);
    TestPooling(32, 32, 8, 2, 2, 2, 2, PoolMethod_AVE);
}

TEST(PoolingTest, Uneven)
{
    TestPooling(13, 15, 3, 3, 2, 2, 1, PoolMethod_MAX);
    TestPooling(15, 17, 2, 3, 3, 2, 2, PoolMethod_AVE);
}

