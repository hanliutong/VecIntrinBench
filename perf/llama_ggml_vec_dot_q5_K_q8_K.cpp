#include "perf_test.h"
#include <vector>
#include <cmath>
#include <cstring>
#include <algorithm>

#define QK_K 256
#define K_SCALE_SIZE 12

typedef uint16_t ggml_half;

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    ggml_half dmin;
    uint8_t scales[K_SCALE_SIZE];
    uint8_t qh[QK_K/8];
    uint8_t qs[QK_K/2];
} block_q5_K;

typedef struct {
    float d;
    int8_t qs[QK_K];
    int16_t bsums[QK_K/16];
} block_q8_K;

void ggml_vec_dot_q5_K_q8_K(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc);

static void quantize_q5_K_ref(const float * __restrict x, block_q5_K * __restrict y, int k) {
    const int nb = k / QK_K;
    for (int i = 0; i < nb; i++) {
        float max_val = 0.0f;
        float min_val = 0.0f;
        for (int j = 0; j < QK_K; j++) {
            if (x[i*QK_K + j] > max_val) max_val = x[i*QK_K + j];
            if (x[i*QK_K + j] < min_val) min_val = x[i*QK_K + j];
        }
        
        float d = (max_val - min_val) / 31.0f;
        float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        y[i].d = ggml_fp32_to_fp16(d);
        y[i].dmin = ggml_fp32_to_fp16(min_val);
        
        memset(y[i].scales, 1, K_SCALE_SIZE);
        memset(y[i].qh, 0, QK_K/8);
        
        for (int j = 0; j < QK_K; j++) {
            int q = (int)roundf((x[i*QK_K + j] - min_val) * id);
            q = std::max(0, std::min(31, q));
            
            if (j < QK_K/2) {
                y[i].qs[j] = (q & 0x0F);
            } else {
                y[i].qs[j - QK_K/2] |= ((q & 0x0F) << 4);
            }
            
            if (q & 0x10) {
                y[i].qh[j / 8] |= (1 << (j % 8));
            }
        }
    }
}

static void quantize_q8_K_ref(const float * __restrict x, block_q8_K * __restrict y, int k) {
    const int nb = k / QK_K;
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK_K; j++) {
            float v = std::abs(x[i*QK_K + j]);
            if (v > amax) amax = v;
        }
        
        float d = amax / 127.0f;
        float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        y[i].d = d;
        
        for (int j = 0; j < QK_K; j++) {
            y[i].qs[j] = (int8_t)roundf(x[i*QK_K + j] * id);
        }
        
        memset(y[i].bsums, 0, sizeof(y[i].bsums));
        for (int j = 0; j < QK_K/16; j++) {
            int sum = 0;
            for (int l = 0; l < 16; l++) {
                sum += y[i].qs[j*16 + l];
            }
            y[i].bsums[j] = sum;
        }
    }
}

static void BM_VecDotQ5_K_Q8_K(benchmark::State& state) {
    const int n = state.range(0);
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    for (int i = 0; i < n; i++) {
        vec_a[i] = sin(i * 0.01f);
        vec_b[i] = cos(i * 0.01f);
    }
    
    std::vector<block_q5_K> q5_blocks(n / QK_K);
    std::vector<block_q8_K> q8_blocks(n / QK_K);
    quantize_q5_K_ref(vec_a.data(), q5_blocks.data(), n);
    quantize_q8_K_ref(vec_b.data(), q8_blocks.data(), n);
    
    float result = 0.0f;

    for (auto _ : state) {
        ggml_vec_dot_q5_K_q8_K(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }

    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (sizeof(float) + sizeof(float)));
}

BENCHMARK(BM_VecDotQ5_K_Q8_K)->Arg(256)->Arg(512)->Arg(1024)->Arg(2048);
