#include <inttypes.h>

void volk_16i_convert_8i(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points) {
    int8_t* outputVectorPtr = outputVector;
    const int16_t* inputVectorPtr = inputVector;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *outputVectorPtr++ = ((int8_t)(*inputVectorPtr++ >> 8));
    }
}
