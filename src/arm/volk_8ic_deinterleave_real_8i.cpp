#include <arm_neon.h>

void volk_8ic_deinterleave_real_8i(int8_t* iBuffer,
                                    const int8_t* complexVector,
                                    unsigned int num_points)
{
    const unsigned int thirtysecondPoints = num_points / 32;

    for (unsigned int number = 0; number < thirtysecondPoints; number++) {
        int8x16x2_t cplx0 = vld2q_s8(complexVector);
        int8x16x2_t cplx1 = vld2q_s8(complexVector + 32);

        vst1q_s8(iBuffer, cplx0.val[0]);
        vst1q_s8(iBuffer + 16, cplx1.val[0]);

        iBuffer += 32;
        complexVector += 64;
    }

    const int8_t* complexVectorPtr = complexVector;
    for (unsigned int number = thirtysecondPoints * 32; number < num_points; number++) {
        *iBuffer++ = *complexVectorPtr++;
        complexVectorPtr++;
    }
}
