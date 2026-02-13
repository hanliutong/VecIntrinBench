#include <cstdint>

void volk_16u_x2_add_saturated_16u(uint16_t* outVector,
                                    const uint16_t* inVectorA,
                                    const uint16_t* inVectorB,
                                    unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        uint16_t sum = inVectorA[i] + inVectorB[i];
        outVector[i] = sum | -(uint16_t)(sum < inVectorA[i]);
    }
}
