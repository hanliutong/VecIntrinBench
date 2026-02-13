#include <arm_neon.h>
#include <cstdint>

void volk_16u_x2_add_saturated_16u(uint16_t* outVector,
                                    const uint16_t* inVectorA,
                                    const uint16_t* inVectorB,
                                    unsigned int num_points)
{
    const unsigned int sixteenthPoints = num_points / 16;
    unsigned int number = 0;

    for (; number < sixteenthPoints; number++) {
        uint16x8_t a0 = vld1q_u16(inVectorA);
        uint16x8_t b0 = vld1q_u16(inVectorB);
        uint16x8_t a1 = vld1q_u16(inVectorA + 8);
        uint16x8_t b1 = vld1q_u16(inVectorB + 8);
        vst1q_u16(outVector, vqaddq_u16(a0, b0));
        vst1q_u16(outVector + 8, vqaddq_u16(a1, b1));
        inVectorA += 16;
        inVectorB += 16;
        outVector += 16;
    }

    for (number = sixteenthPoints * 16; number < num_points; number++) {
        uint32_t sum = (uint32_t)(*inVectorA++) + (uint32_t)(*inVectorB++);
        if (sum > 65535)
            sum = 65535;
        *outVector++ = (uint16_t)sum;
    }
}
