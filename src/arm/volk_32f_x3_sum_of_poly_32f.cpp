#include <arm_neon.h>
#include <algorithm>

#define MAX(X, Y) ((X) > (Y) ? (X) : (Y))

void volk_32f_x3_sum_of_poly_32f(float* target, float* src0, float* center_point_array, float* cutoff, unsigned int num_points)
{
    unsigned int i;
    float zero[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    float accumulator;

    float32x4_t accumulator1_vec, accumulator2_vec, accumulator3_vec, accumulator4_vec;
    accumulator1_vec = vld1q_f32(zero);
    accumulator2_vec = vld1q_f32(zero);
    accumulator3_vec = vld1q_f32(zero);
    accumulator4_vec = vld1q_f32(zero);
    float32x4_t x_to_1, x_to_2, x_to_3, x_to_4;
    float32x4_t cutoff_vector, cpa_0, cpa_1, cpa_2, cpa_3;


    cutoff_vector = vdupq_n_f32(*cutoff);

    cpa_0 = vdupq_n_f32(center_point_array[0]);
    cpa_1 = vdupq_n_f32(center_point_array[1]);
    cpa_2 = vdupq_n_f32(center_point_array[2]);
    cpa_3 = vdupq_n_f32(center_point_array[3]);

    for (i = 0; i < num_points / 4; ++i) {
        x_to_1 = vld1q_f32(src0);

        x_to_1 = vmaxq_f32(x_to_1, cutoff_vector);
        x_to_2 = vmulq_f32(x_to_1, x_to_1);
        x_to_3 = vmulq_f32(x_to_2, x_to_1);
        x_to_4 = vmulq_f32(x_to_3, x_to_1);
        x_to_1 = vmulq_f32(x_to_1, cpa_0);
        x_to_2 = vmulq_f32(x_to_2, cpa_1);
        x_to_3 = vmulq_f32(x_to_3, cpa_2);
        x_to_4 = vmulq_f32(x_to_4, cpa_3);
        accumulator1_vec = vaddq_f32(accumulator1_vec, x_to_1);
        accumulator2_vec = vaddq_f32(accumulator2_vec, x_to_2);
        accumulator3_vec = vaddq_f32(accumulator3_vec, x_to_3);
        accumulator4_vec = vaddq_f32(accumulator4_vec, x_to_4);

        src0 += 4;
    }
    accumulator1_vec = vaddq_f32(accumulator1_vec, accumulator2_vec);
    accumulator3_vec = vaddq_f32(accumulator3_vec, accumulator4_vec);
    accumulator1_vec = vaddq_f32(accumulator1_vec, accumulator3_vec);

    float res_accumulators[4];
    vst1q_f32(res_accumulators, accumulator1_vec);
    accumulator = res_accumulators[0] + res_accumulators[1] + res_accumulators[2] +
                  res_accumulators[3];

    float fst = 0.0;
    float sq = 0.0;
    float thrd = 0.0;
    float frth = 0.0;

    for (i = 4 * (num_points / 4); i < num_points; ++i) {
        fst = *src0++;
        fst = MAX(fst, *cutoff);

        sq = fst * fst;
        thrd = fst * sq;
        frth = sq * sq;
        accumulator += (center_point_array[0] * fst + center_point_array[1] * sq +
                        center_point_array[2] * thrd + center_point_array[3] * frth);
    }

    *target = accumulator + (float)num_points * center_point_array[4];
}
