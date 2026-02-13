#include <riscv_vector.h>

void dropout(float* data, int channels, int size, float scale) 
{
    if (scale == 1.f)
    {
        return;
    }

    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        int n = size;
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);

            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
            _p = __riscv_vfmul_vf_f32m8(_p, scale, vl);
            __riscv_vse32_v_f32m8(ptr, _p, vl);

            ptr += vl;
            n -= vl;
        }
    }
}