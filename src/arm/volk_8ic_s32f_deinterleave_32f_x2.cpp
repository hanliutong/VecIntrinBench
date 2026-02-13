#include <arm_neon.h>

void volk_8ic_s32f_deinterleave_32f_x2(float* iBuffer,
                                        float* qBuffer,
                                        const int8_t* complexVector,
                                        const float scalar,
                                        unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;

    const int8_t* complexVectorPtr = complexVector;
    float* iBufferPtr = iBuffer;
    float* qBufferPtr = qBuffer;
    const float invScalar = 1.0f / scalar;
    float32x4_t vInvScalar = vdupq_n_f32(invScalar);

    for (; number < eighth_points; number++) {
        int8x8x2_t input = vld2_s8(complexVectorPtr);
        complexVectorPtr += 16;

        int16x8_t iShort = vmovl_s8(input.val[0]);
        int16x8_t qShort = vmovl_s8(input.val[1]);

        int32x4_t iInt0 = vmovl_s16(vget_low_s16(iShort));
        int32x4_t iInt1 = vmovl_s16(vget_high_s16(iShort));
        int32x4_t qInt0 = vmovl_s16(vget_low_s16(qShort));
        int32x4_t qInt1 = vmovl_s16(vget_high_s16(qShort));

        float32x4_t iFloat0 = vcvtq_f32_s32(iInt0);
        float32x4_t iFloat1 = vcvtq_f32_s32(iInt1);
        float32x4_t qFloat0 = vcvtq_f32_s32(qInt0);
        float32x4_t qFloat1 = vcvtq_f32_s32(qInt1);

        iFloat0 = vmulq_f32(iFloat0, vInvScalar);
        iFloat1 = vmulq_f32(iFloat1, vInvScalar);
        qFloat0 = vmulq_f32(qFloat0, vInvScalar);
        qFloat1 = vmulq_f32(qFloat1, vInvScalar);

        vst1q_f32(iBufferPtr, iFloat0);
        vst1q_f32(iBufferPtr + 4, iFloat1);
        vst1q_f32(qBufferPtr, qFloat0);
        vst1q_f32(qBufferPtr + 4, qFloat1);

        iBufferPtr += 8;
        qBufferPtr += 8;
    }

    number = eighth_points * 8;
    for (; number < num_points; number++) {
        *iBufferPtr++ = (float)(*complexVectorPtr++) * invScalar;
        *qBufferPtr++ = (float)(*complexVectorPtr++) * invScalar;
    }
}
