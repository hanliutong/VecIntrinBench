#include <arm_neon.h>
#include <cmath>

static inline float log2f_non_ieee(float f)
{
    float const result = log2f(f);
    if (std::isnan(result))
        return result;
    return std::isinf(result) ? copysignf(127.0f, result) : result;
}


static inline void volk_32f_log2_32f_generic(float* bVector, const float* aVector, unsigned int num_points)
{
    float* bPtr = bVector;
    const float* aPtr = aVector;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *bPtr++ = log2f_non_ieee(*aPtr++);
    }
}

static inline float32x4_t _vlog2_poly_neonv8(float32x4_t x)
{
    const float32x4_t c0 = vdupq_n_f32(+0x1.a8a726p+1f);
    const float32x4_t c1 = vdupq_n_f32(-0x1.0b7f7ep+2f);
    const float32x4_t c2 = vdupq_n_f32(+0x1.05d9ccp+2f);
    const float32x4_t c3 = vdupq_n_f32(-0x1.4d476cp+1f);
    const float32x4_t c4 = vdupq_n_f32(+0x1.04fc3ap+0f);
    const float32x4_t c5 = vdupq_n_f32(-0x1.c97982p-3f);
    const float32x4_t c6 = vdupq_n_f32(+0x1.57aa42p-6f);

    float32x4_t poly = c6;
    poly = vfmaq_f32(c5, poly, x);
    poly = vfmaq_f32(c4, poly, x);
    poly = vfmaq_f32(c3, poly, x);
    poly = vfmaq_f32(c2, poly, x);
    poly = vfmaq_f32(c1, poly, x);
    poly = vfmaq_f32(c0, poly, x);
    return poly;
}

void volk_32f_log2_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    float* bPtr = bVector;
    const float* aPtr = aVector;
    unsigned int number;
    const unsigned int quarterPoints = num_points / 4;

    const int32x4_t exp_mask = vdupq_n_s32(0x7f800000);
    const int32x4_t mant_mask = vdupq_n_s32(0x007fffff);
    const int32x4_t one_bits = vdupq_n_s32(0x3f800000);
    const int32x4_t exp_bias = vdupq_n_s32(127);
    const float32x4_t one = vdupq_n_f32(1.0f);
    const float32x4_t zero = vdupq_n_f32(0.0f);
    const float32x4_t inf_val = vdupq_n_f32(INFINITY);
    const float32x4_t nan_val = vdupq_n_f32(NAN);
    const float32x4_t neg_inf_out = vdupq_n_f32(-127.0f);
    const float32x4_t pos_inf_out = vdupq_n_f32(127.0f);

    for (number = 0; number < quarterPoints; ++number) {
        float32x4_t aVal = vld1q_f32(aPtr);

        uint32x4_t neg_mask = vcltq_f32(aVal, zero);
        uint32x4_t zero_mask = vceqq_f32(aVal, zero);
        uint32x4_t inf_mask = vceqq_f32(aVal, inf_val);
        uint32x4_t nan_mask = vmvnq_u32(vceqq_f32(aVal, aVal));
        uint32x4_t invalid_mask = vorrq_u32(neg_mask, nan_mask);

        int32x4_t aVal_i = vreinterpretq_s32_f32(aVal);

        int32x4_t exp_i = vshrq_n_s32(vandq_s32(aVal_i, exp_mask), 23);
        exp_i = vsubq_s32(exp_i, exp_bias);
        float32x4_t exp_f = vcvtq_f32_s32(exp_i);

        int32x4_t frac_i = vorrq_s32(vandq_s32(aVal_i, mant_mask), one_bits);
        float32x4_t frac = vreinterpretq_f32_s32(frac_i);

        float32x4_t poly = _vlog2_poly_neonv8(frac);

        float32x4_t bVal = vfmaq_f32(exp_f, poly, vsubq_f32(frac, one));

        bVal = vbslq_f32(zero_mask, neg_inf_out, bVal);
        bVal = vbslq_f32(inf_mask, pos_inf_out, bVal);
        bVal = vbslq_f32(invalid_mask, nan_val, bVal);

        vst1q_f32(bPtr, bVal);

        aPtr += 4;
        bPtr += 4;
    }

    number = quarterPoints * 4;
    volk_32f_log2_32f_generic(bPtr, aPtr, num_points - number);
}