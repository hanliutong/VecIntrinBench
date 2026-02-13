#include <riscv_vector.h>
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

    size_t vl = qk;

    for (; ib < nb; ++ib) {
        // load elements
        vint8m2_t bx_0 = __riscv_vle8_v_i8m2(x[ib].qs, vl);
        vint8m2_t by_0 = __riscv_vle8_v_i8m2(y[ib].qs, vl);

        vint16m4_t vw_mul = __riscv_vwmul_vv_i16m4(bx_0, by_0, vl);

        vint32m1_t v_zero = __riscv_vmv_v_x_i32m1(0, vl);
        vint32m1_t v_sum = __riscv_vwredsum_vs_i16m4_i32m1(vw_mul, v_zero, vl);

        int sumi = __riscv_vmv_x_s_i32m1_i32(v_sum);

        sumf += sumi*(ggml_fp16_to_fp32(x[ib].d)*ggml_fp16_to_fp32(y[ib].d));
    }

    *s = sumf;
}
