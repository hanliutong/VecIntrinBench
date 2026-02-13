#include <inttypes.h>

void volk_8ic_deinterleave_real_16i(int16_t* iBuffer,
                                     const int8_t* complexVector,
                                     unsigned int num_points)
{
    unsigned int number = 0;
    const int8_t* complexVectorPtr = complexVector;
    int16_t* iBufferPtr = iBuffer;
    for (number = 0; number < num_points; number++) {
        *iBufferPtr++ = ((int16_t)(*complexVectorPtr++)) * 128;
        complexVectorPtr++;
    }
}
