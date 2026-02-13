#include <cstdint>
#include <cmath>

void volk_32f_x2_s32f_interleave_16ic(int16_t* complexVector, const float* iBuffer, const float* qBuffer, const float scalar, unsigned int num_points)
{
    int16_t* complexVectorPtr = complexVector;
    const float* iBufferPtr = iBuffer;
    const float* qBufferPtr = qBuffer;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *complexVectorPtr++ = (int16_t)rintf(*iBufferPtr++ * scalar);
        *complexVectorPtr++ = (int16_t)rintf(*qBufferPtr++ * scalar);
    }
}
