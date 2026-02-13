#include <riscv_vector.h>

void bias(float* data, float* bias_data, int channels, int size) 
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        float bias = bias_data[q];
        int n = size;
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);

            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
            vfloat32m8_t _res = __riscv_vfadd_vf_f32m8(_p, bias, vl);
            __riscv_vse32_v_f32m8(ptr, _res, vl);

            ptr += vl;
            n -= vl;
        }
    }
}