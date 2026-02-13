#include <cmath>
#include <riscv_vector.h>

static inline vfloat32m2_t
__riscv_vlog2_poly_f32m2(vfloat32m2_t x, size_t vl, size_t vlmax)
{
    const vfloat32m2_t c0 = __riscv_vfmv_v_f_f32m2(+0x1.a8a726p+1f, vlmax);
    const vfloat32m2_t c1 = __riscv_vfmv_v_f_f32m2(-0x1.0b7f7ep+2f, vlmax);
    const vfloat32m2_t c2 = __riscv_vfmv_v_f_f32m2(+0x1.05d9ccp+2f, vlmax);
    const vfloat32m2_t c3 = __riscv_vfmv_v_f_f32m2(-0x1.4d476cp+1f, vlmax);
    const vfloat32m2_t c4 = __riscv_vfmv_v_f_f32m2(+0x1.04fc3ap+0f, vlmax);
    const vfloat32m2_t c5 = __riscv_vfmv_v_f_f32m2(-0x1.c97982p-3f, vlmax);
    const vfloat32m2_t c6 = __riscv_vfmv_v_f_f32m2(+0x1.57aa42p-6f, vlmax);

    // Horner's method with FMA: c0 + x*(c1 + x*(c2 + ...))
    vfloat32m2_t poly = c6;
    poly = __riscv_vfmadd(poly, x, c5, vl);
    poly = __riscv_vfmadd(poly, x, c4, vl);
    poly = __riscv_vfmadd(poly, x, c3, vl);
    poly = __riscv_vfmadd(poly, x, c2, vl);
    poly = __riscv_vfmadd(poly, x, c1, vl);
    poly = __riscv_vfmadd(poly, x, c0, vl);
    return poly;
}

void volk_32f_log2_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    size_t vlmax = __riscv_vsetvlmax_e32m2();

    const vfloat32m2_t one = __riscv_vfmv_v_f_f32m2(1.0f, vlmax);
    const vint32m2_t one_bits = __riscv_vreinterpret_i32m2(one);
    const vint32m2_t mant_mask = __riscv_vmv_v_x_i32m2(0x7FFFFF, vlmax);
    const vint32m2_t exp_bias = __riscv_vmv_v_x_i32m2(127, vlmax);

    const vfloat32m2_t zero = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    const vfloat32m2_t inf_val = __riscv_vfmv_v_f_f32m2(INFINITY, vlmax);
    const vfloat32m2_t nan_val = __riscv_vfmv_v_f_f32m2(NAN, vlmax);
    const vfloat32m2_t neg_inf_out = __riscv_vfmv_v_f_f32m2(-127.0f, vlmax);
    const vfloat32m2_t pos_inf_out = __riscv_vfmv_v_f_f32m2(127.0f, vlmax);

    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, aVector += vl, bVector += vl) {
        vl = __riscv_vsetvl_e32m2(n);
        vfloat32m2_t v = __riscv_vle32_v_f32m2(aVector, vl);

        // Check for special values
        vbool16_t zero_mask = __riscv_vmfeq(v, zero, vl);
        vbool16_t neg_mask = __riscv_vmflt(v, zero, vl);
        vbool16_t inf_mask = __riscv_vmfeq(v, inf_val, vl);
        vbool16_t nan_mask = __riscv_vmfne(v, v, vl);
        vbool16_t invalid_mask = __riscv_vmor(neg_mask, nan_mask, vl);

        vfloat32m2_t a = __riscv_vfabs(v, vl);
        vfloat32m2_t exp_f = __riscv_vfcvt_f(
            __riscv_vsub(
                __riscv_vsra(__riscv_vreinterpret_i32m2(a), 23, vl), exp_bias, vl),
            vl);
        vfloat32m2_t frac = __riscv_vreinterpret_f32m2(__riscv_vor(
            __riscv_vand(__riscv_vreinterpret_i32m2(v), mant_mask, vl), one_bits, vl));

        // Evaluate degree-6 polynomial with FMA
        vfloat32m2_t poly = __riscv_vlog2_poly_f32m2(frac, vl, vlmax);

        // result = exp + poly * (frac - 1)
        vfloat32m2_t result =
            __riscv_vfmacc(exp_f, poly, __riscv_vfsub(frac, one, vl), vl);

        // Replace special values: zero → -127, inf → 127, neg/NaN → NaN
        result = __riscv_vmerge(result, neg_inf_out, zero_mask, vl);
        result = __riscv_vmerge(result, pos_inf_out, inf_mask, vl);
        result = __riscv_vmerge(result, nan_val, invalid_mask, vl);

        __riscv_vse32(bVector, result, vl);
    }
}