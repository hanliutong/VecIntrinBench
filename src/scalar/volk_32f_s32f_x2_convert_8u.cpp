#include <inttypes.h>
#include <math.h>

void volk_32f_s32f_x2_convert_8u(uint8_t* outputVector,
                                  const float* inputVector,
                                  const float scale,
                                  const float bias,
                                  unsigned int num_points)
{
    const float* inputVectorPtr = inputVector;
    const float min_val = 0.0f;
    const float max_val = UINT8_MAX;

    for (unsigned int number = 0; number < num_points; number++) {
        const float r = *inputVectorPtr++ * scale + bias;
        if (r > max_val) {
            outputVector[number] = (uint8_t)(max_val);
        } else if (r < min_val) {
            outputVector[number] = (uint8_t)(min_val);
        } else {
            outputVector[number] = (uint8_t)(rintf(r));
        }
    }
}
