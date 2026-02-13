#include <riscv_vector.h>

void volk_8u_x2_add_saturated_8u(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inVectorA += vl, inVectorB += vl, outVector += vl) {
        vl = __riscv_vsetvl_e8m8(n);
        vuint8m8_t a = __riscv_vle8_v_u8m8(inVectorA, vl);
        vuint8m8_t b = __riscv_vle8_v_u8m8(inVectorB, vl);
        __riscv_vse8(outVector, __riscv_vsaddu(a, b, vl), vl);
    }
}
