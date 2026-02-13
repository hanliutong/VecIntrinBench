#include <inttypes.h>

void volk_16i_x2_add_saturated_16i(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        int16_t a = inVectorA[i];
        int16_t b = inVectorB[i];
        int16_t sum = a + b;
        int16_t overflow = ((a ^ sum) & (b ^ sum)) >> 15;
        int16_t sat_val = (a >> 15) ^ 0x7FFF;
        outVector[i] = (overflow & sat_val) | (~overflow & sum);
    }
}
