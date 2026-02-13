#include <riscv_vector.h>
#include <inttypes.h>

void volk_16i_convert_8i(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points) {
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vint16m8_t v = __riscv_vle16_v_i16m8(inputVector, vl);
        __riscv_vse8(outputVector, __riscv_vnsra(v, 8, vl), vl);
    }
}
