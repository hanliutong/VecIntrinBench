#include <riscv_vector.h>

void volk_8ic_deinterleave_real_16i(int16_t* iBuffer,
                                     const int8_t* complexVector,
                                     unsigned int num_points)
{
    const int16_t* in = (const int16_t*)complexVector;
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, in += vl, iBuffer += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vint16m8_t v = __riscv_vle16_v_i16m8(in, vl);
        __riscv_vse16(iBuffer, __riscv_vsra(__riscv_vsll(v, 8, vl), 1, vl), vl);
    }
}
