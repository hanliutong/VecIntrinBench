#include <arm_neon.h>

void volk_64f_x2_dot_prod_64f(double* result, const double* input, const double* taps, unsigned int num_points)
{
    const unsigned int eighthPoints = num_points / 8;
    unsigned int number = 0;

    float64x2_t acc0 = vdupq_n_f64(0.0);
    float64x2_t acc1 = vdupq_n_f64(0.0);
    float64x2_t acc2 = vdupq_n_f64(0.0);
    float64x2_t acc3 = vdupq_n_f64(0.0);

    for (; number < eighthPoints; number++) {
        acc0 = vfmaq_f64(acc0, vld1q_f64(input), vld1q_f64(taps));
        acc1 = vfmaq_f64(acc1, vld1q_f64(input + 2), vld1q_f64(taps + 2));
        acc2 = vfmaq_f64(acc2, vld1q_f64(input + 4), vld1q_f64(taps + 4));
        acc3 = vfmaq_f64(acc3, vld1q_f64(input + 6), vld1q_f64(taps + 6));
        input += 8;
        taps += 8;
    }

    acc0 = vaddq_f64(acc0, acc1);
    acc2 = vaddq_f64(acc2, acc3);
    acc0 = vaddq_f64(acc0, acc2);

    double dot = vaddvq_f64(acc0);

    for (number = eighthPoints * 8; number < num_points; number++) {
        dot += (*input++) * (*taps++);
    }
    *result = dot;
}
