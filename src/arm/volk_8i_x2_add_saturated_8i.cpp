#include <arm_neon.h>

void volk_8i_x2_add_saturated_8i(int8_t* outVector,
                                  const int8_t* inVectorA,
                                  const int8_t* inVectorB,
                                  unsigned int num_points)
{
    const unsigned int thirtysecondPoints = num_points / 32;
    unsigned int number = 0;

    for (; number < thirtysecondPoints; number++) {
        int8x16_t a0 = vld1q_s8(inVectorA);
        int8x16_t b0 = vld1q_s8(inVectorB);
        int8x16_t a1 = vld1q_s8(inVectorA + 16);
        int8x16_t b1 = vld1q_s8(inVectorB + 16);
        vst1q_s8(outVector, vqaddq_s8(a0, b0));
        vst1q_s8(outVector + 16, vqaddq_s8(a1, b1));
        inVectorA += 32;
        inVectorB += 32;
        outVector += 32;
    }

    for (number = thirtysecondPoints * 32; number < num_points; number++) {
        int16_t sum = (int16_t)(*inVectorA++) + (int16_t)(*inVectorB++);
        if (sum > 127)
            sum = 127;
        else if (sum < -128)
            sum = -128;
        *outVector++ = (int8_t)sum;
    }
}
