#include "perf_test.h"
#include <vector>
#include <cmath>
#include <cstring>

#define QK8_0 32

typedef uint16_t ggml_half;

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    int8_t qs[QK8_0];
} block_q8_0;

void ggml_vec_dot_q8_0_q8_0(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc);

static void quantize_q8_0(const std::vector<float>& data, std::vector<block_q8_0>& blocks) {
    const int nb = data.size() / QK8_0;
    blocks.resize(nb);
    
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK8_0; j++) {
            float val = std::abs(data[i * QK8_0 + j]);
            if (val > amax) amax = val;
        }
        const float d = amax / 127.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        blocks[i].d = ggml_fp32_to_fp16(d);
        for (int j = 0; j < QK8_0; j++) {
            blocks[i].qs[j] = (int8_t)roundf(data[i * QK8_0 + j] * id);
        }
    }
}

static void BM_VecDotQ8_0Q8_0(benchmark::State& state) {
    const int n = state.range(0);
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    for (int i = 0; i < n; i++) {
        vec_a[i] = sin(i * 0.01f) * 5.0f;
        vec_b[i] = cos(i * 0.01f) * 3.0f;
    }
    
    std::vector<block_q8_0> q8_blocks_a;
    std::vector<block_q8_0> q8_blocks_b;
    quantize_q8_0(vec_a, q8_blocks_a);
    quantize_q8_0(vec_b, q8_blocks_b);
    
    float result = 0.0f;

    for (auto _ : state) {
        ggml_vec_dot_q8_0_q8_0(n, &result, 0, q8_blocks_a.data(), 0, q8_blocks_b.data(), 0, 1);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }

    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (sizeof(float) + sizeof(float)));
}

BENCHMARK(BM_VecDotQ8_0Q8_0)->Arg(256)->Arg(512)->Arg(1024)->Arg(2048)->Arg(4096)->Arg(8192);
