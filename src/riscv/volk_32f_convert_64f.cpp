#include <riscv_vector.h>

void volk_32f_convert_64f(double* outputVector, const float* inputVector, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e32m4(n);
        vfloat32m4_t v = __riscv_vle32_v_f32m4(inputVector, vl);
        __riscv_vse64(outputVector, __riscv_vfwcvt_f(v, vl), vl);
    }
}
