#include <riscv_vector.h>
#include <cstdint>

void volk_64f_convert_32f(float* outputVector, const double* inputVector, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e64m8(n);
        vfloat64m8_t v = __riscv_vle64_v_f64m8(inputVector, vl);
        __riscv_vse32(outputVector, __riscv_vfncvt_f(v, vl), vl);
    }
}
