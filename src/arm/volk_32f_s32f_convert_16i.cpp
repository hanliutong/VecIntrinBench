#include <arm_neon.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>

void volk_32f_s32f_convert_16i(int16_t* outputVector,
                                const float* inputVector,
                                const float scalar,
                                unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int sixteenthPoints = num_points / 16;

    const float* inputVectorPtr = inputVector;
    int16_t* outputVectorPtr = outputVector;

    float min_val = SHRT_MIN;
    float max_val = SHRT_MAX;
    float r;

    float32x4_t vScalar = vdupq_n_f32(scalar);
    float32x4_t vmin_val = vdupq_n_f32(min_val);
    float32x4_t vmax_val = vdupq_n_f32(max_val);

    for (; number < sixteenthPoints; number++) {
        float32x4_t inputVal0 = vld1q_f32(inputVectorPtr);
        float32x4_t inputVal1 = vld1q_f32(inputVectorPtr + 4);
        float32x4_t inputVal2 = vld1q_f32(inputVectorPtr + 8);
        float32x4_t inputVal3 = vld1q_f32(inputVectorPtr + 12);
        inputVectorPtr += 16;

        float32x4_t ret0 =
            vmaxq_f32(vminq_f32(vmulq_f32(inputVal0, vScalar), vmax_val), vmin_val);
        float32x4_t ret1 =
            vmaxq_f32(vminq_f32(vmulq_f32(inputVal1, vScalar), vmax_val), vmin_val);
        float32x4_t ret2 =
            vmaxq_f32(vminq_f32(vmulq_f32(inputVal2, vScalar), vmax_val), vmin_val);
        float32x4_t ret3 =
            vmaxq_f32(vminq_f32(vmulq_f32(inputVal3, vScalar), vmax_val), vmin_val);

        int32x4_t intVal0 = vcvtnq_s32_f32(ret0);
        int32x4_t intVal1 = vcvtnq_s32_f32(ret1);
        int32x4_t intVal2 = vcvtnq_s32_f32(ret2);
        int32x4_t intVal3 = vcvtnq_s32_f32(ret3);

        int16x4_t narrow0 = vqmovn_s32(intVal0);
        int16x4_t narrow1 = vqmovn_s32(intVal1);
        int16x4_t narrow2 = vqmovn_s32(intVal2);
        int16x4_t narrow3 = vqmovn_s32(intVal3);
        int16x8_t result0 = vcombine_s16(narrow0, narrow1);
        int16x8_t result1 = vcombine_s16(narrow2, narrow3);

        vst1q_s16(outputVectorPtr, result0);
        vst1q_s16(outputVectorPtr + 8, result1);
        outputVectorPtr += 16;
    }

    number = sixteenthPoints * 16;
    for (; number < num_points; number++) {
        r = inputVector[number] * scalar;
        if (r > max_val)
            r = max_val;
        else if (r < min_val)
            r = min_val;
        outputVector[number] = (int16_t)rintf(r);
    }
}
