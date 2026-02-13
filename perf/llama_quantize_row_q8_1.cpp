#include "perf_test.h"
#include <vector>
#include <cmath>
#include <cstring>

#define QK8_1 32

typedef uint16_t ggml_half;

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    ggml_half s;
    int8_t qs[QK8_1];
} block_q8_1;

void quantize_row_q8_1(const float * __restrict x, void * __restrict vy, int64_t k);

static void BM_QuantizeRowQ8_1(benchmark::State& state) {
    const int n = state.range(0);
    std::vector<float> input(n);
    std::vector<block_q8_1> output(n / QK8_1);

    for (int i = 0; i < n; i++) {
        input[i] = sin(i * 0.01f) * 10.0f;
    }

    for (auto _ : state) {
        quantize_row_q8_1(input.data(), output.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }

    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * sizeof(float));
}

BENCHMARK(BM_QuantizeRowQ8_1)->Arg(256)->Arg(512)->Arg(1024)->Arg(2048)->Arg(4096);
