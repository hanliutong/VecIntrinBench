#include "perf_test.h"
#include <vector>
#include <cmath>
#include <cstring>
#include <algorithm>

#define QK4_1 32
#define QK8_1 32

typedef uint16_t ggml_half;

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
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

void ggml_vec_dot_q4_1_q8_1(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc);

void quantize_q4_1(const std::vector<float>& data, std::vector<block_q4_1>& blocks) {
    const int nb = data.size() / QK4_1;
    blocks.resize(nb);
    
    for (int i = 0; i < nb; i++) {
        float min = data[i * QK4_1];
        float max = data[i * QK4_1];
        
        for (int j = 1; j < QK4_1; j++) {
            float val = data[i * QK4_1 + j];
            if (val < min) min = val;
            if (val > max) max = val;
        }
        
        const float d = (max - min) / 15.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        blocks[i].d = ggml_fp32_to_fp16(d);
        blocks[i].m = ggml_fp32_to_fp16(min);
        
        for (int j = 0; j < QK4_1 / 2; j++) {
            int v0 = (int)roundf((data[i * QK4_1 + 2 * j] - min) * id);
            int v1 = (int)roundf((data[i * QK4_1 + 2 * j + 1] - min) * id);
            v0 = std::max(0, std::min(15, v0));
            v1 = std::max(0, std::min(15, v1));
            blocks[i].qs[j] = (v0 & 0x0F) | ((v1 & 0x0F) << 4);
        }
    }
}

static void quantize_q8_1(const std::vector<float>& data, std::vector<block_q8_1>& blocks) {
    const int nb = data.size() / QK8_1;
    blocks.resize(nb);
    
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK8_1; j++) {
            float val = std::abs(data[i * QK8_1 + j]);
            if (val > amax) amax = val;
        }
        
        const float d = amax / 127.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        blocks[i].d = ggml_fp32_to_fp16(d);
        
        int sum = 0;
        for (int j = 0; j < QK8_1; j++) {
            int8_t q = (int8_t)roundf(data[i * QK8_1 + j] * id);
            blocks[i].qs[j] = q;
            sum += q;
        }
        
        blocks[i].s = ggml_fp32_to_fp16(d * sum);
    }
}

static void BM_VecDotQ4_1Q8_1(benchmark::State& state) {
    const int n = state.range(0);
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    for (int i = 0; i < n; i++) {
        vec_a[i] = sin(i * 0.01f);
        vec_b[i] = cos(i * 0.01f);
    }
    
    std::vector<block_q4_1> q4_blocks;
    std::vector<block_q8_1> q8_blocks;
    quantize_q4_1(vec_a, q4_blocks);
    quantize_q8_1(vec_b, q8_blocks);
    
    float result = 0.0f;

    for (auto _ : state) {
        ggml_vec_dot_q4_1_q8_1(n, &result, 0, q4_blocks.data(), 0, q8_blocks.data(), 0, 1);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }

    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (sizeof(float) + sizeof(float)));
}

BENCHMARK(BM_VecDotQ4_1Q8_1)->Arg(256)->Arg(512)->Arg(1024)->Arg(2048)->Arg(4096)->Arg(8192);
