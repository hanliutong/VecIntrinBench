#include <riscv_vector.h>

void volk_8ic_deinterleave_16i_x2(int16_t* iBuffer,
                                   int16_t* qBuffer,
                                   const int8_t* complexVector,
                                   unsigned int num_points)
{
    const uint16_t* in = (const uint16_t*)complexVector;
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, in += vl, iBuffer += vl, qBuffer += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vuint16m8_t vc = __riscv_vle16_v_u16m8(in, vl);
        vuint16m8_t vr = __riscv_vsll(vc, 8, vl);
        vuint16m8_t vi = __riscv_vand(vc, 0xFF00, vl);
        __riscv_vse16((uint16_t*)iBuffer, vr, vl);
        __riscv_vse16((uint16_t*)qBuffer, vi, vl);
    }
}
