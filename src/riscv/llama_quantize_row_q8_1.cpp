#include <riscv_vector.h>
#include <stdint.h>
#include <cassert>

#define QK8_1 32

typedef uint16_t ggml_half;

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    __builtin_memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    ggml_half s;
    int8_t qs[QK8_1];
} block_q8_1;

void quantize_row_q8_1(const float * __restrict x, void * __restrict vy, int64_t k) {
    assert(k % QK8_1 == 0);
    const int nb = k / QK8_1;

    block_q8_1 * __restrict y = (block_q8_1 *)vy;

    size_t vl = QK8_1;

    for (int i = 0; i < nb; i++) {
        vfloat32m8_t v_x   = __riscv_vle32_v_f32m8(x+i*QK8_1, vl);

        vfloat32m8_t vfabs = __riscv_vfabs_v_f32m8(v_x, vl);
        vfloat32m1_t tmp   = __riscv_vfmv_v_f_f32m1(0.0, vl);
        vfloat32m1_t vmax  = __riscv_vfredmax_vs_f32m8_f32m1(vfabs, tmp, vl);
        float amax = __riscv_vfmv_f_s_f32m1_f32(vmax);

        const float d  = amax / ((1 << 7) - 1);
        const float id = d ? 1.0f/d : 0.0f;

        y[i].d = ggml_fp32_to_fp16(d);

        vfloat32m8_t x0 = __riscv_vfmul_vf_f32m8(v_x, id, vl);

        vint16m4_t   vi = __riscv_vfncvt_x_f_w_i16m4(x0, vl);
        vint8m2_t    vs = __riscv_vncvt_x_x_w_i8m2(vi, vl);

        __riscv_vse8_v_i8m2(y[i].qs , vs, vl);

        vint16m1_t tmp2 = __riscv_vmv_v_x_i16m1(0, vl);
        vint16m1_t vwrs = __riscv_vwredsum_vs_i8m2_i16m1(vs, tmp2, vl);

        int sum = __riscv_vmv_x_s_i16m1_i16(vwrs);
        y[i].s = ggml_fp32_to_fp16(sum*d);
    }
}
