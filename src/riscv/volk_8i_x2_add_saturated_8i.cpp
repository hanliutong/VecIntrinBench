#include <riscv_vector.h>

void volk_8i_x2_add_saturated_8i(int8_t* outVector,
                                  const int8_t* inVectorA,
                                  const int8_t* inVectorB,
                                  unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inVectorA += vl, inVectorB += vl, outVector += vl) {
        vl = __riscv_vsetvl_e8m8(n);
        vint8m8_t a = __riscv_vle8_v_i8m8(inVectorA, vl);
        vint8m8_t b = __riscv_vle8_v_i8m8(inVectorB, vl);
        __riscv_vse8(outVector, __riscv_vsadd(a, b, vl), vl);
    }
}
