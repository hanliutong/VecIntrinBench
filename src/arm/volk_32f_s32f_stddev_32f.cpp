#include <arm_neon.h>
#include <math.h>

void volk_32f_s32f_stddev_32f(float* stddev,
                               const float* inputBuffer,
                               const float mean,
                               unsigned int num_points)
{
    float returnValue = 0;
    if (num_points > 0) {
        unsigned int number = 0;
        const unsigned int eighthPoints = num_points / 8;

        const float* aPtr = inputBuffer;

        float32x4_t squareAccumulator0 = vdupq_n_f32(0.0f);
        float32x4_t squareAccumulator1 = vdupq_n_f32(0.0f);

        for (; number < eighthPoints; number++) {
            float32x4_t aVal0 = vld1q_f32(aPtr);
            float32x4_t aVal1 = vld1q_f32(aPtr + 4);
            squareAccumulator0 = vfmaq_f32(squareAccumulator0, aVal0, aVal0);
            squareAccumulator1 = vfmaq_f32(squareAccumulator1, aVal1, aVal1);
            aPtr += 8;
        }
        float32x4_t squareAccumulator = vaddq_f32(squareAccumulator0, squareAccumulator1);
        returnValue = vaddvq_f32(squareAccumulator);

        number = eighthPoints * 8;
        for (; number < num_points; number++) {
            returnValue += (*aPtr) * (*aPtr);
            aPtr++;
        }
        returnValue /= num_points;
        returnValue -= (mean * mean);
        returnValue = sqrtf(returnValue);
    }
    *stddev = returnValue;
}