#include <riscv_vector.h>

#define Mln2 0.6931471805f
#define A 8388608.0f
#define B 1065353216.0f
#define C 60801.0f

void volk_32f_expfast_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    size_t vlmax = __riscv_vsetvlmax_e32m8();
    const vfloat32m8_t ca = __riscv_vfmv_v_f_f32m8(A / Mln2, vlmax);
    const vfloat32m8_t cb = __riscv_vfmv_v_f_f32m8(B - C, vlmax);

    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, aVector += vl, bVector += vl) {
        vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t v = __riscv_vle32_v_f32m8(aVector, vl);
        v = __riscv_vfmadd(v, ca, cb, vl);
        v = __riscv_vreinterpret_f32m8(__riscv_vfcvt_x(v, vl));
        __riscv_vse32(bVector, v, vl);
    }
}