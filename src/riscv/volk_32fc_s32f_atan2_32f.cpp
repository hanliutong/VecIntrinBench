#include <stdint.h>
#include <complex>
#include <cmath>
#include <riscv_vector.h>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }
template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }
template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

#define RISCV_VMFLTZ(T, v, vl) __riscv_vmslt(__riscv_vreinterpret_i##T(v), 0, vl)

void volk_32fc_s32f_atan2_32f(float* outputVector,
                               const lv_32fc_t* inputVector,
                               const float normalizeFactor,
                               unsigned int num_points)
{
    size_t vlmax = __riscv_vsetvlmax_e32m2();

    const vfloat32m2_t norm = __riscv_vfmv_v_f_f32m2(1 / normalizeFactor, vlmax);
    const vfloat32m2_t cpi = __riscv_vfmv_v_f_f32m2(3.1415927f, vlmax);
    const vfloat32m2_t cpio2 = __riscv_vfmv_v_f_f32m2(1.5707964f, vlmax);
    const vfloat32m2_t c1 = __riscv_vfmv_v_f_f32m2(+0x1.ffffeap-1f, vlmax);
    const vfloat32m2_t c3 = __riscv_vfmv_v_f_f32m2(-0x1.55437p-2f, vlmax);
    const vfloat32m2_t c5 = __riscv_vfmv_v_f_f32m2(+0x1.972be6p-3f, vlmax);
    const vfloat32m2_t c7 = __riscv_vfmv_v_f_f32m2(-0x1.1436ap-3f, vlmax);
    const vfloat32m2_t c9 = __riscv_vfmv_v_f_f32m2(+0x1.5785aap-4f, vlmax);
    const vfloat32m2_t c11 = __riscv_vfmv_v_f_f32m2(-0x1.2f3004p-5f, vlmax);
    const vfloat32m2_t c13 = __riscv_vfmv_v_f_f32m2(+0x1.01a37cp-7f, vlmax);

    const vfloat32m2_t zero = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    const vfloat32m2_t inf = __riscv_vfmv_v_f_f32m2(HUGE_VALF, vlmax);
    const vfloat32m2_t pi_4 = __riscv_vfmv_v_f_f32m2(0x1.921fb6p-1f, vlmax);      // π/4
    const vfloat32m2_t three_pi_4 = __riscv_vfmv_v_f_f32m2(0x1.2d97c8p1f, vlmax); // 3π/4

    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e32m2(n);
        vfloat32m2x2_t v = __riscv_vlseg2e32_v_f32m2x2((const float*)inputVector, vl);
        vfloat32m2_t vr = __riscv_vget_f32m2(v, 0), vi = __riscv_vget_f32m2(v, 1);

        // Detect NaN in original inputs before division
        vbool16_t input_nan_mask =
            __riscv_vmor(__riscv_vmfne(vr, vr, vl), __riscv_vmfne(vi, vi, vl), vl);

        // Handle infinity cases per IEEE 754
        vfloat32m2_t vr_abs = __riscv_vfabs(vr, vl);
        vfloat32m2_t vi_abs = __riscv_vfabs(vi, vl);
        vbool16_t vr_inf_mask = __riscv_vmfeq(vr_abs, inf, vl); // |vr| == inf
        vbool16_t vi_inf_mask = __riscv_vmfeq(vi_abs, inf, vl); // |vi| == inf
        vbool16_t vr_pos_mask = __riscv_vmfgt(vr, zero, vl);

        // Build infinity result
        vfloat32m2_t inf_result = zero;
        // Both infinite: ±π/4 or ±3π/4
        vbool16_t both_inf = __riscv_vmand(vi_inf_mask, vr_inf_mask, vl);
        vfloat32m2_t both_inf_result = __riscv_vmerge(three_pi_4, pi_4, vr_pos_mask, vl);
        both_inf_result = __riscv_vfsgnj(both_inf_result, vi, vl); // Copy sign from vi
        inf_result = __riscv_vmerge(inf_result, both_inf_result, both_inf, vl);

        // vi infinite, vr finite: ±π/2
        vbool16_t vi_inf_only = __riscv_vmandn(vi_inf_mask, vr_inf_mask, vl);
        vfloat32m2_t vi_inf_result = __riscv_vfsgnj(cpio2, vi, vl); // π/2 with sign of vi
        inf_result = __riscv_vmerge(inf_result, vi_inf_result, vi_inf_only, vl);

        // vr infinite, vi finite: 0 or ±π
        vbool16_t vr_inf_only = __riscv_vmandn(vr_inf_mask, vi_inf_mask, vl);
        vfloat32m2_t vr_inf_result =
            __riscv_vmerge(__riscv_vfsgnj(cpi, vi, vl),  // π with sign of vi
                           __riscv_vfsgnj(zero, vi, vl), // 0 with sign of vi
                           vr_pos_mask,
                           vl);
        inf_result = __riscv_vmerge(inf_result, vr_inf_result, vr_inf_only, vl);

        vbool16_t any_inf_mask = __riscv_vmor(vi_inf_mask, vr_inf_mask, vl);

        vbool16_t mswap = __riscv_vmfgt(vi_abs, vr_abs, vl);
        vfloat32m2_t numerator = __riscv_vmerge(vi, vr, mswap, vl);
        vfloat32m2_t denominator = __riscv_vmerge(vr, vi, mswap, vl);
        vfloat32m2_t x = __riscv_vfdiv(numerator, denominator, vl);

        // Only handle NaN from division (0/0, inf/inf), not from NaN inputs
        // Replace with numerator to preserve sign (e.g., atan2(-0, 0) = -0)
        vbool16_t x_nan_mask = __riscv_vmfne(x, x, vl);
        // div_nan_mask = x_nan_mask & ~input_nan_mask (vmandn computes vs2 & ~vs1)
        vbool16_t div_nan_mask = __riscv_vmandn(x_nan_mask, input_nan_mask, vl);
        x = __riscv_vmerge(x, numerator, div_nan_mask, vl);

        vfloat32m2_t xx = __riscv_vfmul(x, x, vl);
        vfloat32m2_t p = c13;
        p = __riscv_vfmadd(p, xx, c11, vl);
        p = __riscv_vfmadd(p, xx, c9, vl);
        p = __riscv_vfmadd(p, xx, c7, vl);
        p = __riscv_vfmadd(p, xx, c5, vl);
        p = __riscv_vfmadd(p, xx, c3, vl);
        p = __riscv_vfmadd(p, xx, c1, vl);
        p = __riscv_vfmul(p, x, vl);

        x = __riscv_vfsub(__riscv_vfsgnj(cpio2, x, vl), p, vl);
        p = __riscv_vmerge(p, x, mswap, vl);
        p = __riscv_vfadd_mu(
            RISCV_VMFLTZ(32m2, vr, vl), p, p, __riscv_vfsgnjx(cpi, vi, vl), vl);

        // Select infinity result or normal result
        p = __riscv_vmerge(p, inf_result, any_inf_mask, vl);

        __riscv_vse32(outputVector, __riscv_vfmul(p, norm, vl), vl);
    }
}
