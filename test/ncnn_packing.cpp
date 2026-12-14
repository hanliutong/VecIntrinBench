#include <gtest/gtest.h>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string.h>

void testpacking(float* data, float* out_data, int w, int h, int channels, int d, int elempack, int out_elempack) 
{
    if (channels == 1 && h == 1 && d == 1)    {
        memcpy(out_data, data, sizeof(float) * w * elempack);
        return;
    }

    else if (channels == 1 && d == 1)    {
        int outh = (h * elempack + out_elempack - 1) / out_elempack;
        size_t elemsize = elempack * sizeof(float);
        size_t out_elemsize = out_elempack * sizeof(float);
        size_t lane_size = out_elemsize / out_elempack;

        for (int i = 0; i < outh; i++)
        {
            unsigned char* outptr = (unsigned char*)out_data + (size_t)i * w * out_elemsize;
            for (int j = 0; j < w; j++)
            {
                unsigned char* out_elem_ptr = outptr + j * out_elemsize;
                for (int k = 0; k < out_elempack; k++)
                {
                    int srcy = (i * out_elempack + k) / elempack;
                    if (srcy >= h)
                        break;

                    int srck = (i * out_elempack + k) % elempack;

                    const unsigned char* ptr = (const unsigned char*)data + (size_t)srcy * w * elemsize;
                    const unsigned char* elem_ptr = ptr + j * elemsize;

                    memcpy(out_elem_ptr + k * lane_size, elem_ptr + srck * lane_size, lane_size);
                }
            }
        }
        return;
    }

    else if (d == 1)    {
        int outc = (channels * elempack + out_elempack - 1) / out_elempack;
        size_t elemsize = elempack * sizeof(float);
        size_t out_elemsize = out_elempack * sizeof(float);
        size_t lane_size = out_elemsize / out_elempack;
        for (int q = 0; q < outc; q++)
        {
            float* out = out_data + q * w * h * out_elempack;
            for (int i = 0; i < h; i++)
            {
                unsigned char* outptr = (unsigned char*)out + (size_t)i * w * out_elemsize;
                for (int j = 0; j < w; j++)
                {
                    unsigned char* out_elem_ptr = outptr + j * out_elemsize;

                    for (int k = 0; k < out_elempack; k++)
                    {
                        int srcq = (q * out_elempack + k) / elempack;
                        if (srcq >= channels)
                            break;

                        int srck = (q * out_elempack + k) % elempack;

                        const float* m = data + srcq * w * h * elempack;
                        const unsigned char* ptr = (const unsigned char*)m + (size_t)i * w * elemsize;
                        const unsigned char* elem_ptr = ptr + j * elemsize;

                        memcpy(out_elem_ptr + k * lane_size, elem_ptr + srck * lane_size, lane_size);
                    }
                }
            }
        }
        return;
    }

    else    {
        int outc = (channels * elempack + out_elempack - 1) / out_elempack;
        size_t elemsize = sizeof(float) * elempack;
        size_t out_elemsize = sizeof(float) * out_elempack;
        size_t lane_size = out_elemsize / out_elempack;

        for (int q = 0; q < outc; q++)
        {
            float* out = out_data + q * w * h * d * out_elempack;

            for (int z = 0; z < d; z++)
            {
                for (int i = 0; i < h; i++)
                {
                    unsigned char* outptr = (unsigned char*)out + (size_t)(z * h + i) * w * out_elemsize;

                    for (int j = 0; j < w; j++)
                    {
                        unsigned char* out_elem_ptr = outptr + j * out_elemsize;

                        for (int k = 0; k < out_elempack; k++)
                        {
                            int srcq = (q * out_elempack + k) / elempack;
                            if (srcq >= channels)
                                break;

                            int srck = (q * out_elempack + k) % elempack;

                            const float* m = data + srcq * w * h * d * elempack;
                            const unsigned char* ptr = (const unsigned char*)m + (size_t)(z * h + i) * w * elemsize;
                            const unsigned char* elem_ptr = ptr + j * elemsize;

                            memcpy(out_elem_ptr + k * lane_size, elem_ptr + srck * lane_size, lane_size);
                        }
                    }
                }
            }
        }
        return;
    }
}

extern void packing(float* data, float* out_data,
                    int w, int h, int channels, int d,
                    int elempack, int out_elempack);

inline std::vector<float> RandomData(int n)
{
    std::vector<float> data(n);
    for (int i = 0; i < n; i++)
        data[i] = static_cast<float>(i);    return data;
}
std::vector<float> PackingReference(const std::vector<float>& input,
                                    int w, int h, int channels, int d,
                                    int elempack, int out_elempack)
{
    size_t total_in = (size_t)w * h * channels * d * elempack;
    size_t total_out = (size_t)w * h * ((channels * elempack + out_elempack - 1) / out_elempack) * d * out_elempack;
    std::vector<float> output(total_out);
    testpacking(const_cast<float*>(input.data()), output.data(), w, h, channels, d, elempack, out_elempack);
    return output;
}

void TestPacking(int w, int h, int channels, int d, int elempack, int out_elempack)
{
    size_t total_in = (size_t)w * h * channels * d * elempack;
    size_t total_out = (size_t)w * h * ((channels * elempack + out_elempack - 1) / out_elempack) * d * out_elempack;

    auto input = RandomData(total_in);
    std::vector<float> output(total_out, 0.f);
    std::vector<float> expected = PackingReference(input, w, h, channels, d, elempack, out_elempack);

    packing(input.data(), output.data(), w, h, channels, d, elempack, out_elempack);

    for (size_t i = 0; i < total_out; i++)
    {
        ASSERT_FLOAT_EQ(output[i], expected[i])
            << "Mismatch at index " << i
            << ": got " << output[i]
            << ", expected " << expected[i]
            << " (w=" << w << ", h=" << h << ", c=" << channels
            << ", d=" << d << ", ep=" << elempack << ", oep=" << out_elempack << ")";
    }
}


TEST(PackingTest, Dims1)
{
    TestPacking(16, 1, 1, 1, 4, 1);
    TestPacking(64, 1, 1, 1, 1, 4);
}

TEST(PackingTest, Dims2)
{
    TestPacking(8, 8, 1, 1, 1, 4);
    TestPacking(8, 4, 1, 1, 4, 1);
}

TEST(PackingTest, Dims3)
{
    TestPacking(8, 8, 4, 1, 1, 4);
    TestPacking(8, 8, 2, 1, 4, 1);
}

TEST(PackingTest, Dims4)
{
    TestPacking(5, 6, 8, 11, 1, 4);
    TestPacking(5, 6, 2, 11, 4, 1);
}
