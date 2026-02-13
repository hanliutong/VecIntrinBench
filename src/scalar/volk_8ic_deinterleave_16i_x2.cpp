#include <inttypes.h>

void volk_8ic_deinterleave_16i_x2(int16_t* iBuffer,
                                   int16_t* qBuffer,
                                   const int8_t* complexVector,
                                   unsigned int num_points)
{
    const int8_t* complexVectorPtr = complexVector;
    int16_t* iBufferPtr = iBuffer;
    int16_t* qBufferPtr = qBuffer;
    unsigned int number;
    for (number = 0; number < num_points; number++) {
        *iBufferPtr++ = (int16_t)(*complexVectorPtr++) * 256;
        *qBufferPtr++ = (int16_t)(*complexVectorPtr++) * 256;
    }
}
