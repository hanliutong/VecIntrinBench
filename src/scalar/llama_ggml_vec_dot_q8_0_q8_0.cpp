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

    for (; ib < nb; ++ib) {
        int sumi = 0;

        for (int j = 0; j < qk; j++) {
            sumi += x[ib].qs[j]*y[ib].qs[j];
        }

        sumf += sumi*(ggml_fp16_to_fp32(x[ib].d)*ggml_fp16_to_fp32(y[ib].d));
    }

    *s = sumf;
}
