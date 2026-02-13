#include <arm_neon.h>
#include <cstdint>
#include <float.h>
#include <limits.h>

void volk_32f_index_max_16u(uint16_t* target, const float* src0, uint32_t num_points)
{
    num_points = (num_points > USHRT_MAX) ? USHRT_MAX : num_points;

    if (num_points == 0)
        return;

    const uint32_t quarter_points = num_points / 4;
    const float* inputPtr = src0;
    uint32x4_t vec_indices = { 0, 1, 2, 3 };
    const uint32x4_t vec_incr = vdupq_n_u32(4);

    float32x4_t vec_max = vdupq_n_f32(-FLT_MAX);
    uint32x4_t vec_max_idx = vdupq_n_u32(0);

    for (uint32_t i = 0; i < quarter_points; i++) {
        float32x4_t vec_val = vld1q_f32(inputPtr);
        inputPtr += 4;
        uint32x4_t gt_mask = vcgtq_f32(vec_val, vec_max);
        vec_max_idx = vbslq_u32(gt_mask, vec_indices, vec_max_idx);
        vec_max = vmaxq_f32(vec_val, vec_max);

        vec_indices = vaddq_u32(vec_indices, vec_incr);
    }
    float max_val = vmaxvq_f32(vec_max);
    uint32x4_t max_mask = vceqq_f32(vec_max, vdupq_n_f32(max_val));
    uint32x4_t idx_masked = vbslq_u32(max_mask, vec_max_idx, vdupq_n_u32(UINT32_MAX));
    uint32_t result_idx = vminvq_u32(idx_masked);
    for (uint32_t i = quarter_points * 4; i < num_points; i++) {
        if (src0[i] > max_val) {
            max_val = src0[i];
            result_idx = i;
        }
    }

    *target = (uint16_t)result_idx;
}
