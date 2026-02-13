#include <inttypes.h>

void volk_8ic_deinterleave_real_8i(int8_t* iBuffer,
                                    const int8_t* complexVector,
                                    unsigned int num_points)
{
    unsigned int number = 0;
    const int8_t* complexVectorPtr = complexVector;
    int8_t* iBufferPtr = iBuffer;
    for (number = 0; number < num_points; number++) {
        *iBufferPtr++ = *complexVectorPtr++;
        complexVectorPtr++;
    }
}
