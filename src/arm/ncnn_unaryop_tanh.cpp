#include <arm_neon.h>
#include <cmath>

#define VFMAQ_F32(a, b, c) vfmaq_f32(a, b, c)
#define VFMSQ_F32(a, b, c) vfmsq_f32(a, b, c)

#define c_tanh_tiny 1e-4f
#define c_tanh_hi   9.0f
#define c_tanh_alpha_1  4.89352455891786e-3f
#define c_tanh_alpha_3  6.37261928875436e-4f
#define c_tanh_alpha_5  1.48572235717979e-5f
#define c_tanh_alpha_7  5.12229709037114e-8f
#define c_tanh_alpha_9  -8.60467152213735e-11f
#define c_tanh_alpha_11 2.00018790482477e-13f
#define c_tanh_alpha_13 -2.76076847742355e-16f
#define c_tanh_beta_0 4.89352518554385e-3f
#define c_tanh_beta_2 2.26843463243900e-3f
#define c_tanh_beta_4 1.18534705686654e-4f
#define c_tanh_beta_6 1.19825839466702e-6f

static inline float32x4_t tanh_ps(float32x4_t x)
{
    float32x4_t x2 = vabsq_f32(x);

    uint32x4_t tiny_mask = vcgeq_f32(x2, vdupq_n_f32(c_tanh_tiny));

    x2 = vminq_f32(x2, vdupq_n_f32(c_tanh_hi));

    float32x4_t z = vmulq_f32(x2, x2);

    float32x4_t y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_11), vdupq_n_f32(c_tanh_alpha_13), z);
    y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_9),  y, z);
    y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_7),  y, z);
    y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_5),  y, z);
    y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_3),  y, z);
    y = VFMAQ_F32(vdupq_n_f32(c_tanh_alpha_1),  y, z);
    y = vmulq_f32(y, x2);

    float32x4_t w = VFMAQ_F32(vdupq_n_f32(c_tanh_beta_4), vdupq_n_f32(c_tanh_beta_6), z);
    w = VFMAQ_F32(vdupq_n_f32(c_tanh_beta_2), w, z);
    w = VFMAQ_F32(vdupq_n_f32(c_tanh_beta_0), w, z);

    y = vdivq_f32(y, w);

    uint32x4_t sign_mask = vandq_u32(vreinterpretq_u32_f32(x), vdupq_n_u32(0x80000000u));
    y = vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(y), sign_mask));

    y = vbslq_f32(tiny_mask, y, x);

    return y;
}

void unaryop_tanh(const float* src, float* dst, int size)
{
    int i = 0;
    for (; i + 15 < size; i += 16)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _p2 = vld1q_f32(src + 8);
        float32x4_t _p3 = vld1q_f32(src + 12);
        _p0 = tanh_ps(_p0);
        _p1 = tanh_ps(_p1);
        _p2 = tanh_ps(_p2);
        _p3 = tanh_ps(_p3);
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
        _p0 = tanh_ps(_p0);
        _p1 = tanh_ps(_p1);
        vst1q_f32(dst, _p0);
        vst1q_f32(dst + 4, _p1);
        src += 8;
        dst += 8;
    }
    for (; i + 3 < size; i += 4)
    {
        float32x4_t _p = vld1q_f32(src);
        _p = tanh_ps(_p);
        vst1q_f32(dst, _p);
        src += 4;
        dst += 4;
    }
    for (; i < size; i++)
    {
        *dst = tanhf(*src);
        src++;
        dst++;
    }
}
