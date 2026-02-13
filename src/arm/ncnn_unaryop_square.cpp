#include <arm_neon.h>

void unaryop_square(const float* src, float* dst, int size)
{
    int i = 0;
    for (; i + 15 < size; i += 16)
    {
        float32x4_t _p0 = vld1q_f32(src);
        float32x4_t _p1 = vld1q_f32(src + 4);
        float32x4_t _p2 = vld1q_f32(src + 8);
        float32x4_t _p3 = vld1q_f32(src + 12);
        _p0 = vmulq_f32(_p0, _p0);
        _p1 = vmulq_f32(_p1, _p1);
        _p2 = vmulq_f32(_p2, _p2);
        _p3 = vmulq_f32(_p3, _p3);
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
        _p0 = vmulq_f32(_p0, _p0);
        _p1 = vmulq_f32(_p1, _p1);
        vst1q_f32(dst, _p0);
        vst1q_f32(dst + 4, _p1);
        src += 8;
        dst += 8;
    }
    for (; i + 3 < size; i += 4)
    {
        float32x4_t _p = vld1q_f32(src);
        _p = vmulq_f32(_p, _p);
        vst1q_f32(dst, _p);
        src += 4;
        dst += 4;
    }
    for (; i < size; i++)
    {
        *dst = (*src) * (*src);
        src++;
        dst++;
    }
}
