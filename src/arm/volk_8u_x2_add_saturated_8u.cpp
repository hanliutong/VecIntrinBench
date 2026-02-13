#include <arm_neon.h>

void volk_8u_x2_add_saturated_8u(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points)
{
    const unsigned int thirtysecondPoints = num_points / 32;
    unsigned int number = 0;

    for (; number < thirtysecondPoints; number++) {
        uint8x16_t a0 = vld1q_u8(inVectorA);
        uint8x16_t b0 = vld1q_u8(inVectorB);
        uint8x16_t a1 = vld1q_u8(inVectorA + 16);
        uint8x16_t b1 = vld1q_u8(inVectorB + 16);
        vst1q_u8(outVector, vqaddq_u8(a0, b0));
        vst1q_u8(outVector + 16, vqaddq_u8(a1, b1));
        inVectorA += 32;
        inVectorB += 32;
        outVector += 32;
    }

    for (number = thirtysecondPoints * 32; number < num_points; number++) {
        uint16_t sum = (uint16_t)(*inVectorA++) + (uint16_t)(*inVectorB++);
        if (sum > 255)
            sum = 255;
        *outVector++ = (uint8_t)sum;
    }
}
