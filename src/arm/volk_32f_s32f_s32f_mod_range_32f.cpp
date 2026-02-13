#include <arm_neon.h>
#include <cstddef>
#include <cmath>

static inline void volk_32f_s32f_s32f_mod_range_32f_generic(float* outputVector,
                                                            const float* inputVector,
                                                            const float lower_bound,
                                                            const float upper_bound,
                                                            unsigned int num_points)
{
    float* outPtr = outputVector;
    const float* inPtr;
    const float distance = upper_bound - lower_bound;

    for (inPtr = inputVector; inPtr < inputVector + num_points; inPtr++) {
        float val = *inPtr;
        if (val < lower_bound) {
            float excess = lower_bound - val;
            signed int count = (int)(excess / distance);
            *outPtr = val + (count + 1) * distance;
        } else if (val > upper_bound) {
            float excess = val - upper_bound;
            signed int count = (int)(excess / distance);
            *outPtr = val - (count + 1) * distance;
        } else
            *outPtr = val;
        outPtr++;
    }
}

void volk_32f_s32f_s32f_mod_range_32f(float* outputVector,
                                       const float* inputVector,
                                       const float lower_bound,
                                       const float upper_bound,
                                       unsigned int num_points)
{
    const float32x4_t lower = vdupq_n_f32(lower_bound);
    const float32x4_t upper = vdupq_n_f32(upper_bound);
    const float32x4_t distance = vsubq_f32(upper, lower);
    const float32x4_t fone = vdupq_n_f32(1.0f);
    const float32x4_t fmone = vdupq_n_f32(-1.0f);

    const float* inPtr = inputVector;
    float* outPtr = outputVector;
    const size_t eighth_points = num_points / 8;

    for (size_t counter = 0; counter < eighth_points; counter++) {
        float32x4_t input0 = vld1q_f32(inPtr);
        float32x4_t input1 = vld1q_f32(inPtr + 4);

        uint32x4_t is_smaller0 = vcltq_f32(input0, lower);
        uint32x4_t is_smaller1 = vcltq_f32(input1, lower);
        uint32x4_t is_bigger0 = vcgtq_f32(input0, upper);
        uint32x4_t is_bigger1 = vcgtq_f32(input1, upper);

        float32x4_t excess_low0 = vsubq_f32(lower, input0);
        float32x4_t excess_low1 = vsubq_f32(lower, input1);
        float32x4_t excess_high0 = vsubq_f32(input0, upper);
        float32x4_t excess_high1 = vsubq_f32(input1, upper);
        float32x4_t excess0 = vbslq_f32(is_smaller0, excess_low0, vdupq_n_f32(0.0f));
        float32x4_t excess1 = vbslq_f32(is_smaller1, excess_low1, vdupq_n_f32(0.0f));
        excess0 = vbslq_f32(is_bigger0, excess_high0, excess0);
        excess1 = vbslq_f32(is_bigger1, excess_high1, excess1);

        excess0 = vdivq_f32(excess0, distance);
        excess1 = vdivq_f32(excess1, distance);

        int32x4_t excess_int0 = vcvtq_s32_f32(excess0);
        int32x4_t excess_int1 = vcvtq_s32_f32(excess1);
        excess0 = vcvtq_f32_s32(excess_int0);
        excess1 = vcvtq_f32_s32(excess_int1);

        excess0 = vaddq_f32(excess0, fone);
        excess1 = vaddq_f32(excess1, fone);

        float32x4_t adj0 = vbslq_f32(is_smaller0, fone, vdupq_n_f32(0.0f));
        float32x4_t adj1 = vbslq_f32(is_smaller1, fone, vdupq_n_f32(0.0f));
        adj0 = vbslq_f32(is_bigger0, fmone, adj0);
        adj1 = vbslq_f32(is_bigger1, fmone, adj1);

        excess0 = vmulq_f32(vmulq_f32(excess0, adj0), distance);
        excess1 = vmulq_f32(vmulq_f32(excess1, adj1), distance);
        float32x4_t output0 = vaddq_f32(input0, excess0);
        float32x4_t output1 = vaddq_f32(input1, excess1);

        vst1q_f32(outPtr, output0);
        vst1q_f32(outPtr + 4, output1);
        inPtr += 8;
        outPtr += 8;
    }

    volk_32f_s32f_s32f_mod_range_32f_generic(
        outPtr, inPtr, lower_bound, upper_bound, num_points - eighth_points * 8);
}
