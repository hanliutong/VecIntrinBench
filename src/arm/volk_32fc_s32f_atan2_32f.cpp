#include <stdint.h>
#include <complex>
#include <cmath>
#include <arm_neon.h>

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

static inline float volk_arctan_poly(const float x)
{
    const float a1 = +0x1.ffffeap-1f;
    const float a3 = -0x1.55437p-2f;
    const float a5 = +0x1.972be6p-3f;
    const float a7 = -0x1.1436ap-3f;
    const float a9 = +0x1.5785aap-4f;
    const float a11 = -0x1.2f3004p-5f;
    const float a13 = +0x1.01a37cp-7f;

    const float x_times_x = x * x;
    float arctan = a13;
    arctan = fmaf(x_times_x, arctan, a11);
    arctan = fmaf(x_times_x, arctan, a9);
    arctan = fmaf(x_times_x, arctan, a7);
    arctan = fmaf(x_times_x, arctan, a5);
    arctan = fmaf(x_times_x, arctan, a3);
    arctan = fmaf(x_times_x, arctan, a1);
    arctan *= x;

    return arctan;
}

static inline float volk_atan2(const float y, const float x)
{
    const float pi = 0x1.921fb6p1f;
    const float pi_2 = 0x1.921fb6p0f;
    if (std::isnan(x) || std::isnan(y)) {
        return x + y;
    }
    if (std::isinf(y)) {
        if (std::isinf(x)) {
            const float angle = (x > 0.f) ? (pi_2 / 2.f) : (3.f * pi_2 / 2.f);
            return copysignf(angle, y);
        } else {
            return copysignf(pi_2, y);
        }
    }
    if (std::isinf(x)) {
        return (x > 0.f) ? copysignf(0.f, y) : copysignf(pi, y);
    }

    if (fabs(x) == 0.f) {
        return (fabs(y) == 0.f) ? copysignf(0.f, y) : copysignf(pi_2, y);
    }
    const int swap = fabs(x) < fabs(y);
    const float numerator = swap ? x : y;
    const float denominator = swap ? y : x;
    float input = numerator / denominator;

    if (std::isnan(input)) {
        input = numerator;
    }

    float result = volk_arctan_poly(input);
    result = swap ? (input >= 0.f ? pi_2 : -pi_2) - result : result;
    if (x < 0.f) {
        result += copysignf(pi, y);
    }
    return result;
}

static inline void volk_32fc_s32f_atan2_32f_polynomial(float* outputVector,
                                                       const lv_32fc_t* inputVector,
                                                       const float normalizeFactor,
                                                       unsigned int num_points)
{
    float* outPtr = outputVector;
    const float* inPtr = (float*)inputVector;
    const float invNormalizeFactor = 1.f / normalizeFactor;

    for (unsigned int number = 0; number < num_points; number++) {
        const float x = *inPtr++;
        const float y = *inPtr++;
        *outPtr++ = volk_atan2(y, x) * invNormalizeFactor;
    }
}

static inline float32x4_t _varctan_poly_neonv8(float32x4_t x)
{
    const float32x4_t a1 = vdupq_n_f32(+0x1.ffffeap-1f);
    const float32x4_t a3 = vdupq_n_f32(-0x1.55437p-2f);
    const float32x4_t a5 = vdupq_n_f32(+0x1.972be6p-3f);
    const float32x4_t a7 = vdupq_n_f32(-0x1.1436ap-3f);
    const float32x4_t a9 = vdupq_n_f32(+0x1.5785aap-4f);
    const float32x4_t a11 = vdupq_n_f32(-0x1.2f3004p-5f);
    const float32x4_t a13 = vdupq_n_f32(+0x1.01a37cp-7f);

    const float32x4_t x_sq = vmulq_f32(x, x);
    float32x4_t result = a13;
    result = vfmaq_f32(a11, x_sq, result);
    result = vfmaq_f32(a9, x_sq, result);
    result = vfmaq_f32(a7, x_sq, result);
    result = vfmaq_f32(a5, x_sq, result);
    result = vfmaq_f32(a3, x_sq, result);
    result = vfmaq_f32(a1, x_sq, result);
    result = vmulq_f32(x, result);

    return result;
}

static inline float32x4_t _vinvq_f32(float32x4_t x)
{
    float32x4_t recip = vrecpeq_f32(x);
    recip = vmulq_f32(vrecpsq_f32(x, recip), recip);
    recip = vmulq_f32(vrecpsq_f32(x, recip), recip);
    return recip;
}

void volk_32fc_s32f_atan2_32f(float* outputVector,
                               const lv_32fc_t* complexVector,
                               const float normalizeFactor,
                               unsigned int num_points)
{
    const float* in = (float*)complexVector;
    float* out = outputVector;

    const float invNormalizeFactor = 1.f / normalizeFactor;
    const float32x4_t vInvNorm = vdupq_n_f32(invNormalizeFactor);
    const float32x4_t pi = vdupq_n_f32(0x1.921fb6p1f);
    const float32x4_t pi_2 = vdupq_n_f32(0x1.921fb6p0f);
    const float32x4_t pi_4 = vdupq_n_f32(0x1.921fb6p-1f);
    const float32x4_t three_pi_4 = vdupq_n_f32(0x1.2d97c8p1f);
    const float32x4_t zero = vdupq_n_f32(0.f);
    const float32x4_t inf = vdupq_n_f32(__builtin_huge_valf());
    const uint32x4_t sign_mask = vdupq_n_u32(0x80000000);

    const unsigned int eighth_points = num_points / 8;

    for (unsigned int number = 0; number < eighth_points; number++) {
        float32x4x2_t z0 = vld2q_f32(in);
        float32x4x2_t z1 = vld2q_f32(in + 8);
        in += 16;

        float32x4_t x0 = z0.val[0], y0 = z0.val[1];
        float32x4_t x1 = z1.val[0], y1 = z1.val[1];

        float32x4_t abs_x0 = vabsq_f32(x0);
        float32x4_t abs_y0 = vabsq_f32(y0);

        uint32x4_t input_nan0 =
            vorrq_u32(vmvnq_u32(vceqq_f32(x0, x0)), vmvnq_u32(vceqq_f32(y0, y0)));

        uint32x4_t y_inf0 = vceqq_f32(abs_y0, inf);
        uint32x4_t x_inf0 = vceqq_f32(abs_x0, inf);
        uint32x4_t x_pos0 = vcgtq_f32(x0, zero);
        uint32x4_t both_inf0 = vandq_u32(y_inf0, x_inf0);
        uint32x4_t y_inf_only0 = vbicq_u32(y_inf0, x_inf0);
        uint32x4_t x_inf_only0 = vbicq_u32(x_inf0, y_inf0);
        uint32x4_t any_inf0 = vorrq_u32(y_inf0, x_inf0);

        float32x4_t inf_result0 = zero;
        float32x4_t both_inf_r0 = vbslq_f32(x_pos0, pi_4, three_pi_4);
        both_inf_r0 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(both_inf_r0),
                      vandq_u32(vreinterpretq_u32_f32(y0), sign_mask)));
        inf_result0 = vbslq_f32(both_inf0, both_inf_r0, inf_result0);
        float32x4_t y_inf_r0 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(pi_2),
                      vandq_u32(vreinterpretq_u32_f32(y0), sign_mask)));
        inf_result0 = vbslq_f32(y_inf_only0, y_inf_r0, inf_result0);
        float32x4_t x_inf_r0 = vbslq_f32(
            x_pos0,
            vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(y0), sign_mask)),
            vreinterpretq_f32_u32(
                vorrq_u32(vreinterpretq_u32_f32(pi),
                          vandq_u32(vreinterpretq_u32_f32(y0), sign_mask))));
        inf_result0 = vbslq_f32(x_inf_only0, x_inf_r0, inf_result0);

        uint32x4_t swap_mask0 = vcgtq_f32(abs_y0, abs_x0);
        float32x4_t num0 = vbslq_f32(swap_mask0, x0, y0);
        float32x4_t den0 = vbslq_f32(swap_mask0, y0, x0);
        float32x4_t input0 = vmulq_f32(num0, _vinvq_f32(den0));

        uint32x4_t div_nan0 = vbicq_u32(vmvnq_u32(vceqq_f32(input0, input0)), input_nan0);
        input0 = vbslq_f32(div_nan0, num0, input0);

        float32x4_t result0 = _varctan_poly_neonv8(input0);
        uint32x4_t input_sign0 = vandq_u32(vreinterpretq_u32_f32(input0), sign_mask);
        float32x4_t term0 =
            vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(pi_2), input_sign0));
        term0 = vsubq_f32(term0, result0);
        result0 = vbslq_f32(swap_mask0, term0, result0);

        uint32x4_t x_neg0 = vcltq_f32(x0, zero);
        uint32x4_t y_sign0 = vandq_u32(vreinterpretq_u32_f32(y0), sign_mask);
        float32x4_t pi_adj0 =
            vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(pi), y_sign0));
        result0 = vbslq_f32(x_neg0, vaddq_f32(result0, pi_adj0), result0);

        result0 = vbslq_f32(any_inf0, inf_result0, result0);
        result0 = vmulq_f32(result0, vInvNorm);

        float32x4_t abs_x1 = vabsq_f32(x1);
        float32x4_t abs_y1 = vabsq_f32(y1);

        uint32x4_t input_nan1 =
            vorrq_u32(vmvnq_u32(vceqq_f32(x1, x1)), vmvnq_u32(vceqq_f32(y1, y1)));

        uint32x4_t y_inf1 = vceqq_f32(abs_y1, inf);
        uint32x4_t x_inf1 = vceqq_f32(abs_x1, inf);
        uint32x4_t x_pos1 = vcgtq_f32(x1, zero);
        uint32x4_t both_inf1 = vandq_u32(y_inf1, x_inf1);
        uint32x4_t y_inf_only1 = vbicq_u32(y_inf1, x_inf1);
        uint32x4_t x_inf_only1 = vbicq_u32(x_inf1, y_inf1);
        uint32x4_t any_inf1 = vorrq_u32(y_inf1, x_inf1);

        float32x4_t inf_result1 = zero;
        float32x4_t both_inf_r1 = vbslq_f32(x_pos1, pi_4, three_pi_4);
        both_inf_r1 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(both_inf_r1),
                      vandq_u32(vreinterpretq_u32_f32(y1), sign_mask)));
        inf_result1 = vbslq_f32(both_inf1, both_inf_r1, inf_result1);
        float32x4_t y_inf_r1 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(pi_2),
                      vandq_u32(vreinterpretq_u32_f32(y1), sign_mask)));
        inf_result1 = vbslq_f32(y_inf_only1, y_inf_r1, inf_result1);
        float32x4_t x_inf_r1 = vbslq_f32(
            x_pos1,
            vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(y1), sign_mask)),
            vreinterpretq_f32_u32(
                vorrq_u32(vreinterpretq_u32_f32(pi),
                          vandq_u32(vreinterpretq_u32_f32(y1), sign_mask))));
        inf_result1 = vbslq_f32(x_inf_only1, x_inf_r1, inf_result1);

        uint32x4_t swap_mask1 = vcgtq_f32(abs_y1, abs_x1);
        float32x4_t num1 = vbslq_f32(swap_mask1, x1, y1);
        float32x4_t den1 = vbslq_f32(swap_mask1, y1, x1);
        float32x4_t input1 = vmulq_f32(num1, _vinvq_f32(den1));

        uint32x4_t div_nan1 = vbicq_u32(vmvnq_u32(vceqq_f32(input1, input1)), input_nan1);
        input1 = vbslq_f32(div_nan1, num1, input1);

        float32x4_t result1 = _varctan_poly_neonv8(input1);
        uint32x4_t input_sign1 = vandq_u32(vreinterpretq_u32_f32(input1), sign_mask);
        float32x4_t term1 =
            vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(pi_2), input_sign1));
        term1 = vsubq_f32(term1, result1);
        result1 = vbslq_f32(swap_mask1, term1, result1);

        uint32x4_t x_neg1 = vcltq_f32(x1, zero);
        uint32x4_t y_sign1 = vandq_u32(vreinterpretq_u32_f32(y1), sign_mask);
        float32x4_t pi_adj1 =
            vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(pi), y_sign1));
        result1 = vbslq_f32(x_neg1, vaddq_f32(result1, pi_adj1), result1);

        result1 = vbslq_f32(any_inf1, inf_result1, result1);
        result1 = vmulq_f32(result1, vInvNorm);

        vst1q_f32(out, result0);
        vst1q_f32(out + 4, result1);
        out += 8;
    }

    unsigned int number = eighth_points * 8;
    volk_32fc_s32f_atan2_32f_polynomial(
        out, complexVector + number, normalizeFactor, num_points - number);
}
