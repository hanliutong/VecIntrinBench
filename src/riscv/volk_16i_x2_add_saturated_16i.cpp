#include <riscv_vector.h>
#include <inttypes.h>

void volk_16i_x2_add_saturated_16i(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inVectorA += vl, inVectorB += vl, outVector += vl) {
        vl = __riscv_vsetvl_e16m8(n);
        vint16m8_t a = __riscv_vle16_v_i16m8(inVectorA, vl);
        vint16m8_t b = __riscv_vle16_v_i16m8(inVectorB, vl);
        __riscv_vse16(outVector, __riscv_vsadd(a, b, vl), vl);
    }
}
