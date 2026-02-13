#include <arm_neon.h>
#include <stdint.h>
#include <stddef.h>
#include <cassert>

#define QK8_0 32

typedef uint16_t ggml_half;

inline float ggml_fp16_to_fp32(ggml_half h) {
    uint32_t tmp = ((uint32_t)h) << 16;
    float f;
    __builtin_memcpy(&f, &tmp, sizeof(f));
    return f;
}

typedef struct {
    ggml_half d;
    int8_t qs[QK8_0];
} block_q8_0;

void ggml_vec_dot_q8_0_q8_0(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc) {
    const int qk = QK8_0;
    const int nb = n / qk;

    assert(n % qk == 0);
    assert(nrc == 1);
    (void)nrc;
    (void)bx;
    (void)by;
    (void)bs;

    const block_q8_0 * __restrict x = (const block_q8_0 *)vx;
    const block_q8_0 * __restrict y = (const block_q8_0 *)vy;

    int ib = 0;
    float sumf = 0;

    float32x4_t sumv0 = vdupq_n_f32(0.0f);
    float32x4_t sumv1 = vdupq_n_f32(0.0f);

    for (; ib + 1 < nb; ib += 2) {
        const block_q8_0 * __restrict x0 = &x[ib + 0];
        const block_q8_0 * __restrict x1 = &x[ib + 1];
        const block_q8_0 * __restrict y0 = &y[ib + 0];
        const block_q8_0 * __restrict y1 = &y[ib + 1];

        const int8x16_t x0_0 = vld1q_s8(x0->qs);
        const int8x16_t x0_1 = vld1q_s8(x0->qs + 16);
        const int8x16_t x1_0 = vld1q_s8(x1->qs);
        const int8x16_t x1_1 = vld1q_s8(x1->qs + 16);

        const int8x16_t y0_0 = vld1q_s8(y0->qs);
        const int8x16_t y0_1 = vld1q_s8(y0->qs + 16);
        const int8x16_t y1_0 = vld1q_s8(y1->qs);
        const int8x16_t y1_1 = vld1q_s8(y1->qs + 16);

        sumv0 = vmlaq_n_f32(sumv0, vcvtq_f32_s32(vaddq_s32(
                    vpaddlq_s16(vmull_s8(vget_low_s8 (x0_0), vget_low_s8 (y0_0))),
                    vpaddlq_s16(vmull_s8(vget_high_s8(x0_0), vget_high_s8(y0_0))))),
                ggml_fp16_to_fp32(x0->d)*ggml_fp16_to_fp32(y0->d));

        sumv1 = vmlaq_n_f32(sumv1, vcvtq_f32_s32(vaddq_s32(
                    vpaddlq_s16(vmull_s8(vget_low_s8 (x0_1), vget_low_s8 (y0_1))),
                    vpaddlq_s16(vmull_s8(vget_high_s8(x0_1), vget_high_s8(y0_1))))),
                ggml_fp16_to_fp32(x0->d)*ggml_fp16_to_fp32(y0->d));

        sumv0 = vmlaq_n_f32(sumv0, vcvtq_f32_s32(vaddq_s32(
                    vpaddlq_s16(vmull_s8(vget_low_s8 (x1_0), vget_low_s8 (y1_0))),
                    vpaddlq_s16(vmull_s8(vget_high_s8(x1_0), vget_high_s8(y1_0))))),
                ggml_fp16_to_fp32(x1->d)*ggml_fp16_to_fp32(y1->d));

        sumv1 = vmlaq_n_f32(sumv1, vcvtq_f32_s32(vaddq_s32(
                    vpaddlq_s16(vmull_s8(vget_low_s8 (x1_1), vget_low_s8 (y1_1))),
                    vpaddlq_s16(vmull_s8(vget_high_s8(x1_1), vget_high_s8(y1_1))))),
                ggml_fp16_to_fp32(x1->d)*ggml_fp16_to_fp32(y1->d));
    }

    sumf = vaddvq_f32(sumv0) + vaddvq_f32(sumv1);

    for (; ib < nb; ++ib) {
        int sumi = 0;

        for (int j = 0; j < qk; j++) {
            sumi += x[ib].qs[j]*y[ib].qs[j];
        }

        sumf += sumi*(ggml_fp16_to_fp32(x[ib].d)*ggml_fp16_to_fp32(y[ib].d));
    }

    *s = sumf;
}
