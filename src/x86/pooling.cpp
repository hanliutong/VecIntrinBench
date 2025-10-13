#include "x86_activation.h"
#include <stdlib.h>
#include <vector>

#define PoolMethod_MAX 0
#define PoolMethod_AVE 1

void pooling(float* data, float* out_data, int w, int h, int channels, 
            int kernel_w, int kernel_h, int stride_w, int stride_h, int pooling_type) 
{
    int outw = (w - kernel_w) / stride_w + 1;
    int outh = (h - kernel_h) / stride_h + 1;

    const int maxk = kernel_w * kernel_h;

    std::vector<int> _space_ofs(maxk);
    int* space_ofs = &_space_ofs[0];
    {
        int p1 = 0;
        int p2 = 0;
        int gap = w - kernel_w;
        for (int i = 0; i < kernel_h; i++)
        {
            for (int j = 0; j < kernel_w; j++)
            {
                space_ofs[p1] = p2;
                p1++;
                p2++;
            }
            p2 += gap;
        }
    }
    if (pooling_type == PoolMethod_MAX)
    {
        for (int q = 0; q < channels; q++)
        {
            const float* ptr = data + q * w * h * 4;
            float* outptr = out_data + q * outw * outh * 4;

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    const float* sptr = ptr + i * stride_h * w * 4 + j * stride_w * 4;

                    __m128 _max = _mm_loadu_ps(sptr);

                    for (int k = 0; k < maxk; k++)
                    {
                        __m128 _val = _mm_loadu_ps(sptr + space_ofs[k] * 4);
                        _max = _mm_max_ps(_max, _val);
                    }

                    _mm_storeu_ps(outptr + j * 4, _max);
                }
                outptr += outw * 4;
            }
        }
    }
    else if (pooling_type == PoolMethod_AVE)
    {
        for (int q = 0; q < channels; q++)
        {
            const float* ptr = data + q * w * h * 4;
            float* outptr = out_data + q * outw * outh * 4;

            __m128 _inv_maxk = _mm_set1_ps(1.f / maxk);

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    const float* sptr = ptr + i * stride_h * w * 4 + j * stride_w * 4;

                    __m128 _sum = _mm_set1_ps(0.f);

                    for (int k = 0; k < maxk; k++)
                    {
                        __m128 _val = _mm_loadu_ps(sptr + space_ofs[k] * 4);
                        _sum = _mm_add_ps(_sum, _val);
                    }

                    __m128 _avg = _mm_mul_ps(_sum, _inv_maxk);
                    _mm_storeu_ps(outptr + j * 4, _avg);
                }
                outptr += outw * 4;
            }
        }
    }
}