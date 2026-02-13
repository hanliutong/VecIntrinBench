#include <inttypes.h>

void volk_8i_s32f_convert_32f(float* outputVector,
                              const int8_t* inputVector,
                              const float scalar,
                              unsigned int num_points)
{
    float* outputVectorPtr = outputVector;
    const int8_t* inputVectorPtr = inputVector;
    unsigned int number = 0;
    const float iScalar = 1.0 / scalar;

    for (number = 0; number < num_points; number++) {
        *outputVectorPtr++ = ((float)(*inputVectorPtr++)) * iScalar;
    }
}
