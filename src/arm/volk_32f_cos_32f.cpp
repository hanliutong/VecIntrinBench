#include <arm_neon.h>
#include <cmath>

static inline float32x4_t _vsin_poly_neonv8(float32x4_t x)
{
    const float32x4_t s1 = vdupq_n_f32(-0x1.555552p-3f);
    const float32x4_t s2 = vdupq_n_f32(+0x1.110be2p-7f);
    const float32x4_t s3 = vdupq_n_f32(-0x1.9ab22ap-13f);

    const float32x4_t x2 = vmulq_f32(x, x);
    const float32x4_t x3 = vmulq_f32(x2, x);

    float32x4_t poly = vfmaq_f32(s2, x2, s3);
    poly = vfmaq_f32(s1, x2, poly);
    return vfmaq_f32(x, x3, poly);
}

static inline float32x4_t _vcos_poly_neonv8(float32x4_t x)
{
    const float32x4_t c1 = vdupq_n_f32(-0x1.fffff4p-2f);
    const float32x4_t c2 = vdupq_n_f32(+0x1.554a46p-5f);
    const float32x4_t c3 = vdupq_n_f32(-0x1.661be2p-10f);
    const float32x4_t one = vdupq_n_f32(1.0f);

    const float32x4_t x2 = vmulq_f32(x, x);

    float32x4_t poly = vfmaq_f32(c2, x2, c3);
    poly = vfmaq_f32(c1, x2, poly);
    return vfmaq_f32(one, x2, poly);
}

void volk_32f_cos_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    const float32x4_t two_over_pi = vdupq_n_f32(0x1.45f306p-1f);    // 2/pi
    const float32x4_t pi_over_2_hi = vdupq_n_f32(0x1.921fb6p+0f);   // pi/2 high
    const float32x4_t pi_over_2_lo = vdupq_n_f32(-0x1.777a5cp-25f); // pi/2 low

    const int32x4_t ones = vdupq_n_s32(1);
    const int32x4_t twos = vdupq_n_s32(2);
    const float32x4_t sign_bit = vdupq_n_f32(-0.0f);

    unsigned int number = 0;
    const unsigned int quarterPoints = num_points / 4;

    for (; number < quarterPoints; number++) {
        float32x4_t x = vld1q_f32(aVector);
        aVector += 4;
        float32x4_t n_f = vrndnq_f32(vmulq_f32(x, two_over_pi));
        int32x4_t n = vcvtq_s32_f32(n_f);
        float32x4_t r = vfmsq_f32(x, n_f, pi_over_2_hi);
        r = vfmsq_f32(r, n_f, pi_over_2_lo);
        float32x4_t sin_r = _vsin_poly_neonv8(r);
        float32x4_t cos_r = _vcos_poly_neonv8(r);
        int32x4_t n_and_1 = vandq_s32(n, ones);
        int32x4_t n_plus_1_and_2 = vandq_s32(vaddq_s32(n, ones), twos);

        uint32x4_t swap_mask = vceqq_s32(n_and_1, ones);
        float32x4_t result = vbslq_f32(swap_mask, sin_r, cos_r);

        uint32x4_t neg_mask = vceqq_s32(n_plus_1_and_2, twos);
        result = vreinterpretq_f32_u32(
            veorq_u32(vreinterpretq_u32_f32(result),
                      vandq_u32(neg_mask, vreinterpretq_u32_f32(sign_bit))));

        vst1q_f32(bVector, result);
        bVector += 4;
    }

    for (number = quarterPoints * 4; number < num_points; number++) {
        *bVector++ = cosf(*aVector++);
    }
}