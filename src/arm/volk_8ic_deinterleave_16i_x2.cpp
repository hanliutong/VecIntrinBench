#include <arm_neon.h>

void volk_8ic_deinterleave_16i_x2(int16_t* iBuffer,
                                   int16_t* qBuffer,
                                   const int8_t* complexVector,
                                   unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;
    const int8_t* complexVectorPtr = complexVector;
    int16_t* iBufferPtr = iBuffer;
    int16_t* qBufferPtr = qBuffer;

    for (; number < eighth_points; number++) {
        int8x8x2_t input = vld2_s8(complexVectorPtr);
        complexVectorPtr += 16;

        int16x8_t iVal = vshll_n_s8(input.val[0], 8);
        int16x8_t qVal = vshll_n_s8(input.val[1], 8);

        vst1q_s16(iBufferPtr, iVal);
        vst1q_s16(qBufferPtr, qVal);
        iBufferPtr += 8;
        qBufferPtr += 8;
    }

    number = eighth_points * 8;
    for (; number < num_points; number++) {
        *iBufferPtr++ = ((int16_t)*complexVectorPtr++) * 256;
        *qBufferPtr++ = ((int16_t)*complexVectorPtr++) * 256;
    }
}
