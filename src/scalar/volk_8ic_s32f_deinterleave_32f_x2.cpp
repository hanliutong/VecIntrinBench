#include <inttypes.h>

void volk_8ic_s32f_deinterleave_32f_x2(float* iBuffer,
                                        float* qBuffer,
                                        const int8_t* complexVector,
                                        const float scalar,
                                        unsigned int num_points)
{
    const int8_t* complexVectorPtr = complexVector;
    float* iBufferPtr = iBuffer;
    float* qBufferPtr = qBuffer;
    unsigned int number;
    const float invScalar = 1.0 / scalar;
    for (number = 0; number < num_points; number++) {
        *iBufferPtr++ = (float)(*complexVectorPtr++) * invScalar;
        *qBufferPtr++ = (float)(*complexVectorPtr++) * invScalar;
    }
}
