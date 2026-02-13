#include <arm_neon.h>
#include <inttypes.h>

void volk_16i_convert_8i(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points)
{
    int8_t* outputVectorPtr = outputVector;
    const int16_t* inputVectorPtr = inputVector;
    const unsigned int thirtysecondPoints = num_points / 32;

    for (unsigned int number = 0; number < thirtysecondPoints; number++) {
        int16x8_t in0 = vld1q_s16(inputVectorPtr);
        int16x8_t in1 = vld1q_s16(inputVectorPtr + 8);
        int16x8_t in2 = vld1q_s16(inputVectorPtr + 16);
        int16x8_t in3 = vld1q_s16(inputVectorPtr + 24);

        int8x8_t out0 = vshrn_n_s16(in0, 8);
        int8x8_t out1 = vshrn_n_s16(in1, 8);
        int8x8_t out2 = vshrn_n_s16(in2, 8);
        int8x8_t out3 = vshrn_n_s16(in3, 8);

        vst1q_s8(outputVectorPtr, vcombine_s8(out0, out1));
        vst1q_s8(outputVectorPtr + 16, vcombine_s8(out2, out3));

        inputVectorPtr += 32;
        outputVectorPtr += 32;
    }

    for (unsigned int number = thirtysecondPoints * 32; number < num_points; number++) {
        *outputVectorPtr++ = ((int8_t)(*inputVectorPtr++ >> 8));
    }
}
