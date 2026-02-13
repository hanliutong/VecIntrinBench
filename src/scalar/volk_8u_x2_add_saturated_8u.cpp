#include <inttypes.h>

void volk_8u_x2_add_saturated_8u(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        uint8_t sum = inVectorA[i] + inVectorB[i];
        outVector[i] = sum | -(uint8_t)(sum < inVectorA[i]);
    }
}
