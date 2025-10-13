#include <riscv_vector.h>
#include <stdlib.h>
#include <vector>

#define PoolMethod_MAX 0
#define PoolMethod_AVE 1

void pooling(float* data, float* out_data, int w, int h, int channels, 
            int kernel_w, int kernel_h, int stride_w, int stride_h, int pooling_type) 
{

    const int packn = 4;
    const size_t vl = __riscv_vsetvl_e32m1(packn);
    int elempack = 4;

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

                    vfloat32m1_t _max = __riscv_vle32_v_f32m1(sptr, vl);

                    for (int k = 0; k < maxk; k++)
                    {
                        vfloat32m1_t _val = __riscv_vle32_v_f32m1(sptr + space_ofs[k] * packn, vl);
                        _max = __riscv_vfmax_vv_f32m1(_max, _val, vl);
                    }

                    __riscv_vse32_v_f32m1(outptr + j * packn, _max, vl);
                }

                outptr += outw * packn;
            }
        }
    }
    else if (pooling_type == PoolMethod_AVE)
    {
        for (int q = 0; q < channels; q++)
        {
        const float* ptr = data + q * w * h * 4;
        float* outptr = out_data + q * outw * outh * 4;

            const float inv_maxk = 1.f / maxk;

            for (int i = 0; i < outh; i++)
            {
                for (int j = 0; j < outw; j++)
                {
                    const float* sptr = ptr + i * stride_h * w * 4 + j * stride_w * 4;

                    vfloat32m1_t _sum = __riscv_vfmv_v_f_f32m1(0.f, vl);

                    for (int k = 0; k < maxk; k++)
                    {
                        vfloat32m1_t _val = __riscv_vle32_v_f32m1(sptr + space_ofs[k] * packn, vl);
                        _sum = __riscv_vfadd_vv_f32m1(_sum, _val, vl);
                    }

                    vfloat32m1_t _avg = __riscv_vfmul_vf_f32m1(_sum, inv_maxk, vl);
                    __riscv_vse32_v_f32m1(outptr + j * packn, _avg, vl);
                }

                outptr += outw * packn;
            }
        }
    }
}