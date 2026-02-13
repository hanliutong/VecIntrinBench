#include <arm_neon.h>

void volk_32f_accumulator_s32f(float* result, const float* inputBuffer, unsigned int num_points)
{
    float returnValue = 0;
    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;

    const float* aPtr = inputBuffer;
    float32x4_t accumulator0 = vdupq_n_f32(0.0f);
    float32x4_t accumulator1 = vdupq_n_f32(0.0f);

    for (; number < eighthPoints; number++) {
        float32x4_t aVal0 = vld1q_f32(aPtr);
        float32x4_t aVal1 = vld1q_f32(aPtr + 4);
        accumulator0 = vaddq_f32(accumulator0, aVal0);
        accumulator1 = vaddq_f32(accumulator1, aVal1);
        aPtr += 8;
    }

    accumulator0 = vaddq_f32(accumulator0, accumulator1);
    returnValue = vaddvq_f32(accumulator0);

    number = eighthPoints * 8;
    for (; number < num_points; number++) {
        returnValue += (*aPtr++);
    }
    *result = returnValue;
}
