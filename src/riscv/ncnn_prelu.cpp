#include <riscv_vector.h>

void prelu(float* data, float* slope_data, int channels, int size, int num_slope)
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        int n = size;
        float slope = num_slope > 1 ? slope_data[q] : slope_data[0];
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);
            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);

            vbool4_t _lower = __riscv_vmflt_vf_f32m8_b4(_p, .0f, vl);
            _p = __riscv_vfmul_vf_f32m8_mu(_lower, _p, _p, slope, vl);
            __riscv_vse32_v_f32m8(ptr, _p, vl);

            ptr += vl;
            n -= vl;
        }
    }
}