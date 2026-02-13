#include <arm_neon.h>
#include <cmath>

#define Mln2 0.6931471805f
#define A 8388608.0f
#define B 1065353216.0f
#define C 60801.0f

void volk_32f_expfast_32f(float* bVector, const float* aVector, unsigned int num_points)
{
    float* bPtr = bVector;
    const float* aPtr = aVector;

    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;

    float32x4_t a = vdupq_n_f32(A / Mln2);
    float32x4_t b = vdupq_n_f32(B - C);

    for (; number < eighthPoints; number++) {
        float32x4_t aVal0 = vld1q_f32(aPtr);
        float32x4_t aVal1 = vld1q_f32(aPtr + 4);

        int32x4_t exp0 = vcvtq_s32_f32(vfmaq_f32(b, a, aVal0));
        int32x4_t exp1 = vcvtq_s32_f32(vfmaq_f32(b, a, aVal1));

        float32x4_t bVal0 = vreinterpretq_f32_s32(exp0);
        float32x4_t bVal1 = vreinterpretq_f32_s32(exp1);

        vst1q_f32(bPtr, bVal0);
        vst1q_f32(bPtr + 4, bVal1);

        aPtr += 8;
        bPtr += 8;
    }

    number = eighthPoints * 8;
    for (; number < num_points; number++) {
        *bPtr++ = expf(*aPtr++);
    }
}