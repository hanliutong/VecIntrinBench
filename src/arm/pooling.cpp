#include <arm_neon.h>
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
                    float32x4_t _max = vld1q_f32(sptr);
                    
                    for (int k = 0; k < maxk; k++)
                    {
                        float32x4_t _val = vld1q_f32(sptr + space_ofs[k] * 4);
                        _max = vmaxq_f32(_max, _val);
                    }

                    vst1q_f32(outptr + j * 4, _max);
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

            float32x4_t _inv_maxk = vdupq_n_f32(1.f / maxk);

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    const float* sptr = ptr + i * stride_h * w * 4 + j * stride_w * 4;

                    float32x4_t _sum = vdupq_n_f32(0.f);

                    for (int k = 0; k < maxk; k++)
                    {
                        float32x4_t _val = vld1q_f32(sptr + space_ofs[k] * 4);
                        _sum = vaddq_f32(_sum, _val);
                    }

                    float32x4_t _avg = vmulq_f32(_sum, _inv_maxk);
                    vst1q_f32(outptr + j * 4, _avg);
                }

                outptr += outw * 4;
            }
        }
    }
}