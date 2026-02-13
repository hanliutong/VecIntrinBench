#include <arm_neon.h>

void volk_8i_convert_16i(int16_t* outputVector,
                         const int8_t* inputVector,
                         unsigned int num_points)
{
    int16_t* outputVectorPtr = outputVector;
    const int8_t* inputVectorPtr = inputVector;
    const unsigned int sixteenthPoints = num_points / 16;

    for (unsigned int number = 0; number < sixteenthPoints; number++) {
        int8x16_t in = vld1q_s8(inputVectorPtr);

        int16x8_t out_lo = vshll_n_s8(vget_low_s8(in), 8);
        int16x8_t out_hi = vshll_n_s8(vget_high_s8(in), 8);

        vst1q_s16(outputVectorPtr, out_lo);
        vst1q_s16(outputVectorPtr + 8, out_hi);

        inputVectorPtr += 16;
        outputVectorPtr += 16;
    }

    for (unsigned int number = sixteenthPoints * 16; number < num_points; number++) {
        *outputVectorPtr++ = ((int16_t)(*inputVectorPtr++)) * 256;
    }
}
