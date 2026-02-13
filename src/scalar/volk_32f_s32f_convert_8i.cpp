#include <cstdint>

static inline void volk_32f_s32f_convert_8i_single(int8_t* out, const float in)
{
    int r = (int)(in);
    if (r > 127)
        r = 127;
    else if (r < -128)
        r = -128;
    *out = (int8_t)r;
}

void volk_32f_s32f_convert_8i(int8_t* outputVector,
                              const float* inputVector,
                              const float scalar,
                              unsigned int num_points)
{
    const float* inputVectorPtr = inputVector;

    for (unsigned int number = 0; number < num_points; number++) {
        const float r = *inputVectorPtr++ * scalar;
        volk_32f_s32f_convert_8i_single(&outputVector[number], r);
    }
}
