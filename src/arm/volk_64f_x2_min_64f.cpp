#include <arm_neon.h>

void volk_64f_x2_min_64f(double* cVector, const double* aVector, const double* bVector, unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int quarter_points = num_points / 4;

    for (; number < quarter_points; number++) {
        float64x2_t aVal0 = vld1q_f64(aVector);
        float64x2_t aVal1 = vld1q_f64(aVector + 2);
        float64x2_t bVal0 = vld1q_f64(bVector);
        float64x2_t bVal1 = vld1q_f64(bVector + 2);

        float64x2_t cVal0 = vminq_f64(aVal0, bVal0);
        float64x2_t cVal1 = vminq_f64(aVal1, bVal1);

        vst1q_f64(cVector, cVal0);
        vst1q_f64(cVector + 2, cVal1);

        aVector += 4;
        bVector += 4;
        cVector += 4;
    }

    for (number = quarter_points * 4; number < num_points; number++) {
        const double a = *aVector++;
        const double b = *bVector++;
        *cVector++ = (a < b ? a : b);
    }
}
