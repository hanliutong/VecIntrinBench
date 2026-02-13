#include <arm_neon.h>
#include <cstdint>

void volk_64f_convert_32f(float* outputVector, const double* inputVector, unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;

    for (; number < eighth_points; number++) {
        float64x2_t in0 = vld1q_f64(inputVector);
        float64x2_t in1 = vld1q_f64(inputVector + 2);
        float64x2_t in2 = vld1q_f64(inputVector + 4);
        float64x2_t in3 = vld1q_f64(inputVector + 6);

        float32x2_t out0 = vcvt_f32_f64(in0);
        float32x2_t out1 = vcvt_f32_f64(in1);
        float32x2_t out2 = vcvt_f32_f64(in2);
        float32x2_t out3 = vcvt_f32_f64(in3);

        vst1q_f32(outputVector, vcombine_f32(out0, out1));
        vst1q_f32(outputVector + 4, vcombine_f32(out2, out3));

        inputVector += 8;
        outputVector += 8;
    }

    for (number = eighth_points * 8; number < num_points; number++) {
        *outputVector++ = (float)(*inputVector++);
    }
}
