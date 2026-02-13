#include <riscv_vector.h>

void volk_8ic_deinterleave_real_8i(int8_t* iBuffer,
                                    const int8_t* complexVector,
                                    unsigned int num_points)
{
    const uint16_t* in = (const uint16_t*)complexVector;
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, in += vl, iBuffer += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vuint16m8_t vc = __riscv_vle16_v_u16m8(in, vl);
        __riscv_vse8((uint8_t*)iBuffer, __riscv_vnsrl(vc, 0, vl), vl);
    }
}
