#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32i_s32f_convert_32f(float* outputVector, const int32_t* inputVector, const float scalar, unsigned int num_points);

static void BM_Volk32iS32fConvert32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<int32_t> input(n);
    std::vector<float> output(n);
    float scalar = 256.0f;
    for (int i = 0; i < n; i++) {
        input[i] = (i - n / 2) * 256;
    }
    for (auto _ : state) {
        volk_32i_s32f_convert_32f(output.data(), input.data(), scalar, n);
        benchmark::DoNotOptimize(output.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}
BENCHMARK(BM_Volk32iS32fConvert32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
