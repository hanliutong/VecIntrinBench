#include <arm_neon.h>
#include <inttypes.h>

void volk_16i_x2_add_saturated_16i(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points)
{
    const unsigned int sixteenthPoints = num_points / 16;
    unsigned int number = 0;

    for (; number < sixteenthPoints; number++) {
        int16x8_t a0 = vld1q_s16(inVectorA);
        int16x8_t b0 = vld1q_s16(inVectorB);
        int16x8_t a1 = vld1q_s16(inVectorA + 8);
        int16x8_t b1 = vld1q_s16(inVectorB + 8);
        vst1q_s16(outVector, vqaddq_s16(a0, b0));
        vst1q_s16(outVector + 8, vqaddq_s16(a1, b1));
        inVectorA += 16;
        inVectorB += 16;
        outVector += 16;
    }

    for (number = sixteenthPoints * 16; number < num_points; number++) {
        int32_t sum = (int32_t)(*inVectorA++) + (int32_t)(*inVectorB++);
        if (sum > 32767)
            sum = 32767;
        else if (sum < -32768)
            sum = -32768;
        *outVector++ = (int16_t)sum;
    }
}