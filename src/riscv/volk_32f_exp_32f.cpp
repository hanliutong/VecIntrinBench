#include <riscv_vector.h>
#include <cmath>

void volk_32f_exp_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    size_t vlmax = __riscv_vsetvlmax_e32m2();

    const vfloat32m2_t exp_hi = __riscv_vfmv_v_f_f32m2(88.376259f, vlmax);
    const vfloat32m2_t exp_lo = __riscv_vfmv_v_f_f32m2(-88.376259f, vlmax);
    const vfloat32m2_t log2EF = __riscv_vfmv_v_f_f32m2(1.442695f, vlmax);
    const vfloat32m2_t exp_C1 = __riscv_vfmv_v_f_f32m2(-0.6933594f, vlmax);
    const vfloat32m2_t exp_C2 = __riscv_vfmv_v_f_f32m2(0.000212194f, vlmax);
    const vfloat32m2_t cf1 = __riscv_vfmv_v_f_f32m2(1.0f, vlmax);
    const vfloat32m2_t cf1o2 = __riscv_vfmv_v_f_f32m2(0.5f, vlmax);

    const vfloat32m2_t c0 = __riscv_vfmv_v_f_f32m2(1.9875691500e-4, vlmax);
    const vfloat32m2_t c1 = __riscv_vfmv_v_f_f32m2(1.3981999507e-3, vlmax);
    const vfloat32m2_t c2 = __riscv_vfmv_v_f_f32m2(8.3334519073e-3, vlmax);
    const vfloat32m2_t c3 = __riscv_vfmv_v_f_f32m2(4.1665795894e-2, vlmax);
    const vfloat32m2_t c4 = __riscv_vfmv_v_f_f32m2(1.6666665459e-1, vlmax);
    const vfloat32m2_t c5 = __riscv_vfmv_v_f_f32m2(5.0000001201e-1, vlmax);

    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, aVector += vl, bVector += vl) {
        vl = __riscv_vsetvl_e32m2(n);
        vfloat32m2_t v = __riscv_vle32_v_f32m2(aVector, vl);
        v = __riscv_vfmin(v, exp_hi, vl);
        v = __riscv_vfmax(v, exp_lo, vl);
        vfloat32m2_t fx = __riscv_vfmadd(v, log2EF, cf1o2, vl);

        vfloat32m2_t rtz = __riscv_vfcvt_f(__riscv_vfcvt_rtz_x(fx, vl), vl);
        fx = __riscv_vfsub_mu(__riscv_vmfgt(rtz, fx, vl), rtz, rtz, cf1, vl);
        v = __riscv_vfmacc(v, fx, exp_C1, vl);
        v = __riscv_vfmacc(v, fx, exp_C2, vl);
        vfloat32m2_t vv = __riscv_vfmul(v, v, vl);

        vfloat32m2_t y = c0;
        y = __riscv_vfmadd(y, v, c1, vl);
        y = __riscv_vfmadd(y, v, c2, vl);
        y = __riscv_vfmadd(y, v, c3, vl);
        y = __riscv_vfmadd(y, v, c4, vl);
        y = __riscv_vfmadd(y, v, c5, vl);
        y = __riscv_vfmadd(y, vv, v, vl);
        y = __riscv_vfadd(y, cf1, vl);

        vfloat32m2_t pow2n = __riscv_vreinterpret_f32m2(
            __riscv_vsll(__riscv_vadd(__riscv_vfcvt_rtz_x(fx, vl), 0x7f, vl), 23, vl));

        __riscv_vse32(bVector, __riscv_vfmul(y, pow2n, vl), vl);
    }
}