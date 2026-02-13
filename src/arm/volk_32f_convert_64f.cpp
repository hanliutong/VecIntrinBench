#include <arm_neon.h>

void volk_32f_convert_64f(double* outputVector, const float* inputVector, unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;

    const float* inputPtr = inputVector;
    double* outputPtr = outputVector;

    for (; number < eighth_points; number++) {
        float32x4_t in0 = vld1q_f32(inputPtr);
        float32x4_t in1 = vld1q_f32(inputPtr + 4);

        float64x2_t out0 = vcvt_f64_f32(vget_low_f32(in0));
        float64x2_t out1 = vcvt_f64_f32(vget_high_f32(in0));
        float64x2_t out2 = vcvt_f64_f32(vget_low_f32(in1));
        float64x2_t out3 = vcvt_f64_f32(vget_high_f32(in1));

        vst1q_f64(outputPtr, out0);
        vst1q_f64(outputPtr + 2, out1);
        vst1q_f64(outputPtr + 4, out2);
        vst1q_f64(outputPtr + 6, out3);

        inputPtr += 8;
        outputPtr += 8;
    }

    number = eighth_points * 8;
    for (; number < num_points; number++) {
        *outputPtr++ = (double)(*inputPtr++);
    }
}
