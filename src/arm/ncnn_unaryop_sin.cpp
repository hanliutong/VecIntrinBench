#include <arm_neon.h>
#include <cmath>


#define c_minus_cephes_DP1 -0.78515625
#define c_minus_cephes_DP2 -2.4187564849853515625e-4
#define c_minus_cephes_DP3 -3.77489497744594108e-8
#define c_sincof_p0        -1.9515295891E-4
#define c_sincof_p1        8.3321608736E-3
#define c_sincof_p2        -1.6666654611E-1
#define c_coscof_p0        2.443315711809948E-005
#define c_coscof_p1        -1.388731625493765E-003
#define c_coscof_p2        4.166664568298827E-002
#define c_cephes_FOPI      1.27323954473516 // 4 / M_PI

#define VFMAQ_F32(a, b, c) vfmaq_f32(a, b, c)
#define VFMSQ_F32(a, b, c) vfmsq_f32(a, b, c)

static inline void sincos_ps(float32x4_t x, float32x4_t* ysin, float32x4_t* ycos)
{
    float32x4_t y;

    uint32x4_t emm2;

    uint32x4_t sign_mask_sin, sign_mask_cos;
    sign_mask_sin = vcltq_f32(x, vdupq_n_f32(0));
    x = vabsq_f32(x);

    y = vmulq_f32(x, vdupq_n_f32(c_cephes_FOPI));

    emm2 = vcvtq_u32_f32(y);
    emm2 = vaddq_u32(emm2, vdupq_n_u32(1));
    emm2 = vandq_u32(emm2, vdupq_n_u32(~1));
    y = vcvtq_f32_u32(emm2);

    uint32x4_t poly_mask = vtstq_u32(emm2, vdupq_n_u32(2));

    x = VFMAQ_F32(x, y, vdupq_n_f32(c_minus_cephes_DP1));
    x = VFMAQ_F32(x, y, vdupq_n_f32(c_minus_cephes_DP2));
    x = VFMAQ_F32(x, y, vdupq_n_f32(c_minus_cephes_DP3));

    sign_mask_sin = veorq_u32(sign_mask_sin, vtstq_u32(emm2, vdupq_n_u32(4)));
    sign_mask_cos = vtstq_u32(vsubq_u32(emm2, vdupq_n_u32(2)), vdupq_n_u32(4));

    float32x4_t z = vmulq_f32(x, x);
    float32x4_t y1, y2;

    y1 = VFMAQ_F32(vdupq_n_f32(c_coscof_p1), z, vdupq_n_f32(c_coscof_p0));
    y2 = VFMAQ_F32(vdupq_n_f32(c_sincof_p1), z, vdupq_n_f32(c_sincof_p0));
    y1 = VFMAQ_F32(vdupq_n_f32(c_coscof_p2), y1, z);
    y2 = VFMAQ_F32(vdupq_n_f32(c_sincof_p2), y2, z);
    y1 = vmulq_f32(y1, z);
    y2 = vmulq_f32(y2, z);
    y1 = vmulq_f32(y1, z);
    y1 = VFMSQ_F32(y1, z, vdupq_n_f32(0.5f));
    y2 = VFMAQ_F32(x, y2, x);
    y1 = vaddq_f32(y1, vdupq_n_f32(1));

    float32x4_t ys = vbslq_f32(poly_mask, y1, y2);
    float32x4_t yc = vbslq_f32(poly_mask, y2, y1);
    *ysin = vbslq_f32(sign_mask_sin, vnegq_f32(ys), ys);
    *ycos = vbslq_f32(sign_mask_cos, yc, vnegq_f32(yc));
}

static inline float32x4_t sin_ps(float32x4_t x)
{
    float32x4_t ysin, ycos;
    sincos_ps(x, &ysin, &ycos);
    return ysin;
}

void unaryop_sin(const float* src, float* dst, int size)
{
    int i = 0;
    for (; i + 15 < size; i += 16)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _p2 = vld1q_f32(src + 8);
        float32x4_t _p3 = vld1q_f32(src + 12);
        _p0 = sin_ps(_p0);
        _p1 = sin_ps(_p1);
        _p2 = sin_ps(_p2);
        _p3 = sin_ps(_p3);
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
        _p0 = sin_ps(_p0);
        _p1 = sin_ps(_p1);
        vst1q_f32(dst, _p0);
        vst1q_f32(dst + 4, _p1);
        src += 8;
        dst += 8;
    }
    for (; i + 3 < size; i += 4)
    {
        float32x4_t _p = vld1q_f32(src);
        _p = sin_ps(_p);
        vst1q_f32(dst, _p);
        src += 4;
        dst += 4;
    }
    for (; i < size; i++)
    {
        *dst = sinf(*src);
        src++;
        dst++;
    }
}
