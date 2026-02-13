#include <arm_neon.h>
#include <cstdint>
#include <float.h>
#include <limits.h>

void volk_32f_index_min_16u(uint16_t* target, const float* source, uint32_t num_points)
{
    num_points = (num_points > USHRT_MAX) ? USHRT_MAX : num_points;

    if (num_points == 0)
        return;

    const uint32_t quarter_points = num_points / 4;
    const float* inputPtr = source;

    uint32x4_t vec_indices = { 0, 1, 2, 3 };
    const uint32x4_t vec_incr = vdupq_n_u32(4);

    float32x4_t vec_min = vdupq_n_f32(FLT_MAX);
    uint32x4_t vec_min_idx = vdupq_n_u32(0);

    for (uint32_t i = 0; i < quarter_points; i++) {
        float32x4_t vec_val = vld1q_f32(inputPtr);
        inputPtr += 4;

        uint32x4_t lt_mask = vcltq_f32(vec_val, vec_min);
        vec_min_idx = vbslq_u32(lt_mask, vec_indices, vec_min_idx);

        vec_min = vminq_f32(vec_val, vec_min);

        vec_indices = vaddq_u32(vec_indices, vec_incr);
    }

    float min_val = vminvq_f32(vec_min);
    uint32x4_t min_mask = vceqq_f32(vec_min, vdupq_n_f32(min_val));
    uint32x4_t idx_masked = vbslq_u32(min_mask, vec_min_idx, vdupq_n_u32(UINT32_MAX));
    uint32_t result_idx = vminvq_u32(idx_masked);

    for (uint32_t i = quarter_points * 4; i < num_points; i++) {
        if (source[i] < min_val) {
            min_val = source[i];
            result_idx = i;
        }
    }

    *target = (uint16_t)result_idx;
}
