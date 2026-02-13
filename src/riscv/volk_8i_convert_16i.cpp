#include <riscv_vector.h>

void volk_8i_convert_16i(int16_t* outputVector,
                         const int8_t* inputVector,
                         unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e8m4(n);
        vint16m8_t v = __riscv_vsext_vf2(__riscv_vle8_v_i8m4(inputVector, vl), vl);
        __riscv_vse16(outputVector, __riscv_vsll(v, 8, vl), vl);
    }
}
