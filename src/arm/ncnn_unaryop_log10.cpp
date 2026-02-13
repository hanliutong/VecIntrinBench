#include <arm_neon.h>
#include <cmath>

#define VFMAQ_F32(a, b, c) vfmaq_f32(a, b, c)
#define VFMSQ_F32(a, b, c) vfmsq_f32(a, b, c)

#define c_inv_mant_mask ~0x7f800000u
#define c_cephes_SQRTHF 0.707106781186547524
#define c_cephes_log_p0 7.0376836292E-2
#define c_cephes_log_p1 -1.1514610310E-1
#define c_cephes_log_p2 1.1676998740E-1
#define c_cephes_log_p3 -1.2420140846E-1
#define c_cephes_log_p4 +1.4249322787E-1
#define c_cephes_log_p5 -1.6668057665E-1
#define c_cephes_log_p6 +2.0000714765E-1
#define c_cephes_log_p7 -2.4999993993E-1
#define c_cephes_log_p8 +3.3333331174E-1
#define c_cephes_log_q1 -2.12194440e-4
#define c_cephes_log_q2 0.693359375

static inline float32x4_t log_ps(float32x4_t x)
{
    float32x4_t one = vdupq_n_f32(1);

    x = vmaxq_f32(x, vdupq_n_f32(0));
    uint32x4_t invalid_mask = vcleq_f32(x, vdupq_n_f32(0));

    int32x4_t ux = vreinterpretq_s32_f32(x);

    int32x4_t emm0 = vshrq_n_s32(ux, 23);

    ux = vandq_s32(ux, vdupq_n_s32(c_inv_mant_mask));
    ux = vorrq_s32(ux, vreinterpretq_s32_f32(vdupq_n_f32(0.5f)));
    x = vreinterpretq_f32_s32(ux);

    emm0 = vsubq_s32(emm0, vdupq_n_s32(0x7f));
    float32x4_t e = vcvtq_f32_s32(emm0);

    e = vaddq_f32(e, one);

    uint32x4_t mask = vcltq_f32(x, vdupq_n_f32(c_cephes_SQRTHF));
    float32x4_t tmp = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(x), mask));
    x = vsubq_f32(x, one);
    e = vsubq_f32(e, vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(one), mask)));
    x = vaddq_f32(x, tmp);

    float32x4_t z = vmulq_f32(x, x);

    float32x4_t y = vdupq_n_f32(c_cephes_log_p0);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p1), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p2), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p3), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p4), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p5), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p6), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p7), y, x);
    y = VFMAQ_F32(vdupq_n_f32(c_cephes_log_p8), y, x);
    y = vmulq_f32(y, x);

    y = vmulq_f32(y, z);

    y = VFMAQ_F32(y, e, vdupq_n_f32(c_cephes_log_q1));

    y = VFMSQ_F32(y, z, vdupq_n_f32(0.5f));

    x = vaddq_f32(x, y);
    x = VFMAQ_F32(x, e, vdupq_n_f32(c_cephes_log_q2));
    x = vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(x), invalid_mask));
    return x;
}

static const float c_log10e = 0.434294481903252f;

void unaryop_log10(const float* src, float* dst, int size)
{
    int i = 0;
    for (; i + 15 < size; i += 16)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _p2 = vld1q_f32(src + 8);
        float32x4_t _p3 = vld1q_f32(src + 12);
        _p0 = vmulq_f32(log_ps(_p0), vdupq_n_f32(c_log10e));
        _p1 = vmulq_f32(log_ps(_p1), vdupq_n_f32(c_log10e));
        _p2 = vmulq_f32(log_ps(_p2), vdupq_n_f32(c_log10e));
        _p3 = vmulq_f32(log_ps(_p3), vdupq_n_f32(c_log10e));
        vst1q_f32(dst, _p0);
        vst1q_f32(dst + 4, _p1);
        vst1q_f32(dst + 8, _p2);
        vst1q_f32(dst + 12, _p3);
        src += 16;
        dst += 16;
    }
    for (; i + 7 < size; i += 8)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        _p0 = vmulq_f32(log_ps(_p0), vdupq_n_f32(c_log10e));
        _p1 = vmulq_f32(log_ps(_p1), vdupq_n_f32(c_log10e));
        vst1q_f32(dst, _p0);
        vst1q_f32(dst + 4, _p1);
        src += 8;
        dst += 8;
    }
    for (; i + 3 < size; i += 4)
    {
        float32x4_t _p = vld1q_f32(src);
        _p = vmulq_f32(log_ps(_p), vdupq_n_f32(c_log10e));
        vst1q_f32(dst, _p);
        src += 4;
        dst += 4;
    }
    for (; i < size; i++)
    {
        *dst = log10f(*src);
        src++;
        dst++;
    }
}
