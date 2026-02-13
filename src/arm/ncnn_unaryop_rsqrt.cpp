#include <arm_neon.h>
#include <cmath>

void unaryop_rsqrt(const float* src, float* dst, int size)
{
    int i = 0;
    for (; i + 15 < size; i += 16)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _p2 = vld1q_f32(src + 8);
        float32x4_t _p3 = vld1q_f32(src + 12);
        float32x4_t _reciprocal0 = vrsqrteq_f32(_p0);
        float32x4_t _reciprocal1 = vrsqrteq_f32(_p1);
        float32x4_t _reciprocal2 = vrsqrteq_f32(_p2);
        float32x4_t _reciprocal3 = vrsqrteq_f32(_p3);
        _reciprocal0 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p0, _reciprocal0), _reciprocal0), _reciprocal0);
        _reciprocal1 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p1, _reciprocal1), _reciprocal1), _reciprocal1);
        _reciprocal2 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p2, _reciprocal2), _reciprocal2), _reciprocal2);
        _reciprocal3 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p3, _reciprocal3), _reciprocal3), _reciprocal3);
        vst1q_f32(dst, _reciprocal0);
        vst1q_f32(dst + 4, _reciprocal1);
        vst1q_f32(dst + 8, _reciprocal2);
        vst1q_f32(dst + 12, _reciprocal3);
        src += 16;
        dst += 16;
    }
    for (; i + 7 < size; i += 8)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _reciprocal0 = vrsqrteq_f32(_p0);
        float32x4_t _reciprocal1 = vrsqrteq_f32(_p1);
        _reciprocal0 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p0, _reciprocal0), _reciprocal0), _reciprocal0);
        _reciprocal1 = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p1, _reciprocal1), _reciprocal1), _reciprocal1);
        vst1q_f32(dst, _reciprocal0);
        vst1q_f32(dst + 4, _reciprocal1);
        src += 8;
        dst += 8;
    }
    for (; i + 3 < size; i += 4)
    {
        float32x4_t _p = vld1q_f32(src);
        float32x4_t _reciprocal = vrsqrteq_f32(_p);
        _reciprocal = vmulq_f32(vrsqrtsq_f32(vmulq_f32(_p, _reciprocal), _reciprocal), _reciprocal);
        vst1q_f32(dst, _reciprocal);
        src += 4;
        dst += 4;
    }
    for (; i < size; i++)
    {
        *dst = 1.f / sqrtf(*src);
        src++;
        dst++;
    }
}
