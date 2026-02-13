#include <riscv_vector.h>
#include <cstdint>

void volk_16u_x2_add_saturated_16u(uint16_t* outVector,
                                    const uint16_t* inVectorA,
                                    const uint16_t* inVectorB,
                                    unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inVectorA += vl, inVectorB += vl, outVector += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vuint16m8_t a = __riscv_vle16_v_u16m8(inVectorA, vl);
        vuint16m8_t b = __riscv_vle16_v_u16m8(inVectorB, vl);
        __riscv_vse16(outVector, __riscv_vsaddu(a, b, vl), vl);
    }
}
