#include <string.h>
#include <riscv_vector.h>

void packing(float* data, float* out_data, int w, int h, int channels, int d, int elempack, int out_elempack) 
{
    bool pack1to4 = elempack == 1 && out_elempack == 4;
    bool pack4to1 = elempack == 4 && out_elempack == 1;
    size_t elemsize = sizeof(float) * elempack;

    if (channels == 1 && h == 1 && d == 1)    {
        memcpy(out_data, data, sizeof(float) * w * elempack);
        return;
    }

    else if (channels == 1 && d == 1)    {
        int outh = h * elempack / out_elempack;
        size_t out_elemsize = elemsize / elempack * out_elempack;
        if (pack1to4)
        {
            for (int i = 0; i < outh; i++)
            {
                const float* r0 = data + w * i * 4 * elempack;
                const float* r1 = data + w * (i * 4 + 1) * elempack;
                const float* r2 = data + w * (i * 4 + 2) * elempack;
                const float* r3 = data + w * (i * 4 + 3) * elempack;

                float* outptr = out_data + w * i * out_elempack;

                int n = w;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m2(n);

                    vfloat32m2_t _p0 = __riscv_vle32_v_f32m2(r0, vl);
                    vfloat32m2_t _p1 = __riscv_vle32_v_f32m2(r1, vl);
                    vfloat32m2_t _p2 = __riscv_vle32_v_f32m2(r2, vl);
                    vfloat32m2_t _p3 = __riscv_vle32_v_f32m2(r3, vl);
                    __riscv_vsseg4e32_v_f32m2x4(outptr, __riscv_vcreate_v_f32m2x4(_p0, _p1, _p2, _p3), vl);

                    r0 += vl;
                    r1 += vl;
                    r2 += vl;
                    r3 += vl;
                    outptr += vl * 4;
                    n -= vl;
                }
            }
        }
        if (pack4to1)
        {
            for (int i = 0; i < h; i++)
            {
                const float* r0 = data + w * i * elempack;

                float* outptr0 = out_data + w * i * 4;
                float* outptr1 = out_data + w * (i * 4 + 1);
                float* outptr2 = out_data + w * (i * 4 + 2);
                float* outptr3 = out_data + w * (i * 4 + 3);

                int n = w;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m2(n);

                    vfloat32m2x4_t _p = __riscv_vlseg4e32_v_f32m2x4(r0, vl);

                    __riscv_vse32_v_f32m2(outptr0, __riscv_vget_v_f32m2x4_f32m2(_p, 0), vl);
                    __riscv_vse32_v_f32m2(outptr1, __riscv_vget_v_f32m2x4_f32m2(_p, 1), vl);
                    __riscv_vse32_v_f32m2(outptr2, __riscv_vget_v_f32m2x4_f32m2(_p, 2), vl);
                    __riscv_vse32_v_f32m2(outptr3, __riscv_vget_v_f32m2x4_f32m2(_p, 3), vl);

                    r0 += vl * 4;
                    outptr0 += vl;
                    outptr1 += vl;
                    outptr2 += vl;
                    outptr3 += vl;
                    n -= vl;
                }
            }
        }
        return;
    }

    else
    {
        int size = w * h * d;
        int outc = channels * elempack / out_elempack;
        size_t out_elemsize = elemsize / elempack * out_elempack;

        if (pack1to4)
        {
            for (int q = 0; q < outc; q++)
            {
                const float* r0 = data + w * h * d * q * 4 * elempack;
                const float* r1 = data + w * h * d * (q * 4 + 1) * elempack;
                const float* r2 = data + w * h * d * (q * 4 + 2) * elempack;
                const float* r3 = data + w * h * d * (q * 4 + 3) * elempack;

                float* outptr = out_data + w * h * d * q * out_elempack;

                int n = size;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m2(n);

                    vfloat32m2_t _p0 = __riscv_vle32_v_f32m2(r0, vl);
                    vfloat32m2_t _p1 = __riscv_vle32_v_f32m2(r1, vl);
                    vfloat32m2_t _p2 = __riscv_vle32_v_f32m2(r2, vl);
                    vfloat32m2_t _p3 = __riscv_vle32_v_f32m2(r3, vl);

                    __riscv_vsseg4e32_v_f32m2x4(outptr, __riscv_vcreate_v_f32m2x4(_p0, _p1, _p2, _p3), vl);

                    r0 += vl;
                    r1 += vl;
                    r2 += vl;
                    r3 += vl;
                    outptr += vl * 4;
                    n -= vl;
                }
            }
        }
        if (pack4to1)
        {
            for (int q = 0; q < channels; q++)
            {
                const float* r0 = data + w * h * d * q * elempack;

                float* outptr0 = out_data + w * h * d * q * 4 * out_elempack;
                float* outptr1 = out_data + w * h * d * (q * 4 + 1) * out_elempack;
                float* outptr2 = out_data + w * h * d * (q * 4 + 2) * out_elempack;
                float* outptr3 = out_data + w * h * d * (q * 4 + 3) * out_elempack;

                int n = size;
                while (n > 0)
                {
                    size_t vl = __riscv_vsetvl_e32m2(n);

                    vfloat32m2x4_t _p = __riscv_vlseg4e32_v_f32m2x4(r0, vl);
                    __riscv_vse32_v_f32m2(outptr0, __riscv_vget_v_f32m2x4_f32m2(_p, 0), vl);
                    __riscv_vse32_v_f32m2(outptr1, __riscv_vget_v_f32m2x4_f32m2(_p, 1), vl);
                    __riscv_vse32_v_f32m2(outptr2, __riscv_vget_v_f32m2x4_f32m2(_p, 2), vl);
                    __riscv_vse32_v_f32m2(outptr3, __riscv_vget_v_f32m2x4_f32m2(_p, 3), vl);

                    r0 += vl * 4;
                    outptr0 += vl;
                    outptr1 += vl;
                    outptr2 += vl;
                    outptr3 += vl;
                    n -= vl;
                }
            }
        }
        return;
    }
}
