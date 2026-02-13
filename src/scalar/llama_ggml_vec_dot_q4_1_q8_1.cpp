#include <stdint.h>
#include <stddef.h>
#include <cassert>

#define QK4_1 32
#define QK8_1 32

typedef uint16_t ggml_half;

inline float ggml_fp16_to_fp32(ggml_half h) {
    uint32_t tmp = ((uint32_t)h) << 16;
    float f;
    __builtin_memcpy(&f, &tmp, sizeof(f));
    return f;
}

typedef struct {
    ggml_half d;
    ggml_half m;
    uint8_t qs[QK4_1 / 2];
} block_q4_1;

typedef struct {
    ggml_half d;
    ggml_half s;
    int8_t qs[QK8_1];
} block_q8_1;

void ggml_vec_dot_q4_1_q8_1(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc) {
    const int qk = QK8_1;
    const int nb = n / qk;

    assert(n % qk == 0);
    assert(nrc == 1);
    (void)nrc;
    (void)bx;
    (void)by;
    (void)bs;

    const block_q4_1 * __restrict x = (const block_q4_1 *)vx;
    const block_q8_1 * __restrict y = (const block_q8_1 *)vy;

    int ib = 0;
    float sumf = 0;

    for (; ib < nb; ++ib) {
        int sumi0 = 0;
        int sumi1 = 0;

        for (int j = 0; j < qk/2; ++j) {
            const int v0 = (x[ib].qs[j] & 0x0F);
            const int v1 = (x[ib].qs[j] >>   4);

            sumi0 += (v0 * y[ib].qs[j]);
            sumi1 += (v1 * y[ib].qs[j + qk/2]);
        }

        int sumi = sumi0 + sumi1;
        sumf += (ggml_fp16_to_fp32(x[ib].d)*ggml_fp16_to_fp32(y[ib].d))*sumi + ggml_fp16_to_fp32(x[ib].m)*ggml_fp16_to_fp32(y[ib].s);
    }

    *s = sumf;
}
