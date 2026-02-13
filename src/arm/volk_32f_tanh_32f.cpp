#include <arm_neon.h>

static inline void
volk_32f_tanh_32f_series(float* cVector, const float* aVector, unsigned int num_points)
{
    float* cPtr = cVector;
    const float* aPtr = aVector;
    for (unsigned int number = 0; number < num_points; number++) {
        if (*aPtr > 4.97)
            *cPtr++ = 1;
        else if (*aPtr <= -4.97)
            *cPtr++ = -1;
        else {
            float x2 = (*aPtr) * (*aPtr);
            float a = (*aPtr) * (135135.0f + x2 * (17325.0f + x2 * (378.0f + x2)));
            float b = 135135.0f + x2 * (62370.0f + x2 * (3150.0f + x2 * 28.0f));
            *cPtr++ = a / b;
            aPtr++;
        }
    }
}

void volk_32f_tanh_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;

    float* cPtr = cVector;
    const float* aPtr = aVector;
    const float32x4_t const1 = vdupq_n_f32(135135.0f);
    const float32x4_t const2 = vdupq_n_f32(17325.0f);
    const float32x4_t const3 = vdupq_n_f32(378.0f);
    const float32x4_t const4 = vdupq_n_f32(62370.0f);
    const float32x4_t const5 = vdupq_n_f32(3150.0f);
    const float32x4_t const6 = vdupq_n_f32(28.0f);

    for (; number < eighthPoints; number++) {
        float32x4_t aVal0 = vld1q_f32(aPtr);
        float32x4_t aVal1 = vld1q_f32(aPtr + 4);
        float32x4_t x2_0 = vmulq_f32(aVal0, aVal0);
        float32x4_t x2_1 = vmulq_f32(aVal1, aVal1);
        float32x4_t inner_a0 = vaddq_f32(const3, x2_0);
        float32x4_t inner_a1 = vaddq_f32(const3, x2_1);
        inner_a0 = vfmaq_f32(const2, x2_0, inner_a0);
        inner_a1 = vfmaq_f32(const2, x2_1, inner_a1);
        inner_a0 = vfmaq_f32(const1, x2_0, inner_a0);
        inner_a1 = vfmaq_f32(const1, x2_1, inner_a1);
        float32x4_t a0 = vmulq_f32(aVal0, inner_a0);
        float32x4_t a1 = vmulq_f32(aVal1, inner_a1);
        float32x4_t inner_b0 = vfmaq_f32(const5, x2_0, const6);
        float32x4_t inner_b1 = vfmaq_f32(const5, x2_1, const6);
        inner_b0 = vfmaq_f32(const4, x2_0, inner_b0);
        inner_b1 = vfmaq_f32(const4, x2_1, inner_b1);
        float32x4_t b0 = vfmaq_f32(const1, x2_0, inner_b0);
        float32x4_t b1 = vfmaq_f32(const1, x2_1, inner_b1);
        float32x4_t cVal0 = vdivq_f32(a0, b0);
        float32x4_t cVal1 = vdivq_f32(a1, b1);

        vst1q_f32(cPtr, cVal0);
        vst1q_f32(cPtr + 4, cVal1);
        aPtr += 8;
        cPtr += 8;
    }

    number = eighthPoints * 8;
    volk_32f_tanh_32f_series(cPtr, aPtr, num_points - number);
}
