#include <inttypes.h>

void volk_8i_x2_add_saturated_8i(int8_t* outVector,
                                  const int8_t* inVectorA,
                                  const int8_t* inVectorB,
                                  unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        int8_t a = inVectorA[i];
        int8_t b = inVectorB[i];
        int8_t sum = a + b;
        int8_t overflow = ((a ^ sum) & (b ^ sum)) >> 7;
        int8_t sat_val = (a >> 7) ^ 0x7F;
        outVector[i] = (overflow & sat_val) | (~overflow & sum);
    }
}
