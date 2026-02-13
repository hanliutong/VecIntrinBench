#include <stdint.h>
#include <cassert>
#include <cmath>
#include <algorithm>

#define QK8_0 32

typedef uint16_t ggml_half;

// FP16转FP32
inline float ggml_fp16_to_fp32(ggml_half h) {
    uint32_t tmp = ((uint32_t)h) << 16;
    float f;
    __builtin_memcpy(&f, &tmp, sizeof(f));
    return f;
}

// FP32转FP16
inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    __builtin_memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    int8_t qs[QK8_0];
} block_q8_0;

void quantize_row_q8_0(const float * __restrict x, void * __restrict vy, int64_t k) {
    assert(k % QK8_0 == 0);
    const int nb = k / QK8_0;
    
    block_q8_0 * __restrict y = (block_q8_0 *)vy;

    for (int i = 0; i < nb; i++) {
        float amax = 0.0f; // absolute max

        for (int j = 0; j < QK8_0; j++) {
            const float v = x[i*QK8_0 + j];
            amax = std::max(amax, fabsf(v));
        }

        const float d = amax / ((1 << 7) - 1);
        const float id = d ? 1.0f/d : 0.0f;

        y[i].d = ggml_fp32_to_fp16(d);

        for (int j = 0; j < QK8_0; ++j) {
            const float x0 = x[i*QK8_0 + j]*id;
            y[i].qs[j] = roundf(x0);
        }
    }
}
