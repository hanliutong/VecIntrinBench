#include <inttypes.h>
#include <limits.h>
#include <math.h>

void volk_32f_s32f_convert_16i(int16_t* outputVector,
                                const float* inputVector,
                                const float scalar,
                                unsigned int num_points)
{
    int16_t* outputVectorPtr = outputVector;
    const float* inputVectorPtr = inputVector;
    unsigned int number = 0;
    float min_val = SHRT_MIN;
    float max_val = SHRT_MAX;
    float r;

    for (number = 0; number < num_points; number++) {
        r = *inputVectorPtr++ * scalar;
        if (r > max_val)
            r = max_val;
        else if (r < min_val)
            r = min_val;
        *outputVectorPtr++ = (int16_t)rintf(r);
    }
}
