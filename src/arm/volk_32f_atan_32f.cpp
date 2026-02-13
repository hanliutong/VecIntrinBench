#include <arm_neon.h>
#include <cmath>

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

static inline float volk_arctan(const float x)
{
    const float pi_2 = 0x1.921fb6p0f;
    if (std::isnan(x)) {
        return x;
    }
    if (std::isinf(x)) {
        return copysignf(pi_2, x);
    }

    if (fabs(x) < 1.f) {
        return volk_arctan_poly(x);
    } else {
        return copysignf(pi_2, x) - volk_arctan_poly(1.f / x);
    }
}

static inline float32x4_t _vinvq_f32(float32x4_t x)
{
    float32x4_t recip = vrecpeq_f32(x);
    recip = vmulq_f32(vrecpsq_f32(x, recip), recip);
    recip = vmulq_f32(vrecpsq_f32(x, recip), recip);
    return recip;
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

void volk_32f_atan_32f(float* out, const float* in, unsigned int num_points)
{
    const float32x4_t one = vdupq_n_f32(1.f);
    const float32x4_t pi_over_2 = vdupq_n_f32(0x1.921fb6p0f);
    const uint32x4_t sign_mask = vdupq_n_u32(0x80000000);

    const unsigned int eighth_points = num_points / 8;

    for (unsigned int number = 0; number < eighth_points; number++) {
        float32x4_t x0 = vld1q_f32(in);
        float32x4_t x1 = vld1q_f32(in + 4);
        in += 8;

        float32x4_t abs_x0 = vabsq_f32(x0);
        uint32x4_t swap_mask0 = vcgtq_f32(abs_x0, one);
        float32x4_t x_star0 = vbslq_f32(swap_mask0, _vinvq_f32(x0), x0);
        float32x4_t result0 = _varctan_poly_neonv8(x_star0);
        uint32x4_t x_star_sign0 = vandq_u32(vreinterpretq_u32_f32(x_star0), sign_mask);
        float32x4_t term0 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(pi_over_2), x_star_sign0));
        term0 = vsubq_f32(term0, result0);
        result0 = vbslq_f32(swap_mask0, term0, result0);

        float32x4_t abs_x1 = vabsq_f32(x1);
        uint32x4_t swap_mask1 = vcgtq_f32(abs_x1, one);
        float32x4_t x_star1 = vbslq_f32(swap_mask1, _vinvq_f32(x1), x1);
        float32x4_t result1 = _varctan_poly_neonv8(x_star1);
        uint32x4_t x_star_sign1 = vandq_u32(vreinterpretq_u32_f32(x_star1), sign_mask);
        float32x4_t term1 = vreinterpretq_f32_u32(
            vorrq_u32(vreinterpretq_u32_f32(pi_over_2), x_star_sign1));
        term1 = vsubq_f32(term1, result1);
        result1 = vbslq_f32(swap_mask1, term1, result1);

        vst1q_f32(out, result0);
        vst1q_f32(out + 4, result1);
        out += 8;
    }

    for (unsigned int number = eighth_points * 8; number < num_points; number++) {
        *out++ = volk_arctan(*in++);
    }
}