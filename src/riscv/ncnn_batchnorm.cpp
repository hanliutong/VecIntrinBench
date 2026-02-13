#include <riscv_vector.h>

void batchnorm(float* data, float* a_data, float* b_data, int channels, int h, int w)
{
    if (channels == 1 && h == 1)
    {
        float* ptr = data;
        const float* ptr_a = a_data;
        const float* ptr_b = b_data;
        int n = w;
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);
            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
            vfloat32m8_t _a = __riscv_vle32_v_f32m8(ptr_a, vl);
            vfloat32m8_t _b = __riscv_vle32_v_f32m8(ptr_b, vl);
            _p = __riscv_vfmadd_vv_f32m8(_p, _b, _a, vl);
            __riscv_vse32_v_f32m8(ptr, _p, vl);
            ptr += vl;
            ptr_a += vl;
            ptr_b += vl;
            n -= vl;
        }
    }

    else if (channels == 1)
    {
        for (int i = 0; i < h; i++)
        {
            float* ptr = data + i * w;
            float a = a_data[i];
            float b = b_data[i];
            int n = w;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);
                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                _p = __riscv_vfmul_vf_f32m8(_p, b, vl);
                _p = __riscv_vfadd_vf_f32m8(_p, a, vl);
                __riscv_vse32_v_f32m8(ptr, _p, vl);

                ptr += vl;
                n -= vl;
            }
        }
    }
    else
    {
        int size = w * h;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            float a = a_data[q];
            float b = b_data[q];
            int n = size;
            while (n > 0)
            {
                size_t vl = __riscv_vsetvl_e32m8(n);
                vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
                _p = __riscv_vfmul_vf_f32m8(_p, b, vl);
                _p = __riscv_vfadd_vf_f32m8(_p, a, vl);
                __riscv_vse32_v_f32m8(ptr, _p, vl);

                ptr += vl;
                n -= vl;
            }
        }
    }
}
