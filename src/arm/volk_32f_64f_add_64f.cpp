#include <arm_neon.h>

void volk_32f_64f_add_64f(double* cVector, const float* aVector, const double* bVector, unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int quarter_points = num_points / 4;

    double* cPtr = cVector;
    const float* aPtr = aVector;
    const double* bPtr = bVector;

    for (; number < quarter_points; number++) {
        float32x4_t aVal_f32 = vld1q_f32(aPtr);
        float64x2_t bVal0 = vld1q_f64(bPtr);
        float64x2_t bVal1 = vld1q_f64(bPtr + 2);

        float64x2_t aVal0 = vcvt_f64_f32(vget_low_f32(aVal_f32));
        float64x2_t aVal1 = vcvt_f64_f32(vget_high_f32(aVal_f32));

        float64x2_t cVal0 = vaddq_f64(aVal0, bVal0);
        float64x2_t cVal1 = vaddq_f64(aVal1, bVal1);

        vst1q_f64(cPtr, cVal0);
        vst1q_f64(cPtr + 2, cVal1);

        aPtr += 4;
        bPtr += 4;
        cPtr += 4;
    }

    number = quarter_points * 4;
    for (; number < num_points; number++) {
        *cPtr++ = ((double)(*aPtr++)) + (*bPtr++);
    }
}
