#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_accumulator_s32f(float* result, const float* inputBuffer, unsigned int num_points);

static void BM_Volk32fAccumulatorS32f(benchmark::State& state) {
    int n = state.range(0);
    float* input = new float[n];
    float result = 0.0f;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i) * 0.1f;
    }
    
    for (auto _ : state) {
        volk_32f_accumulator_s32f(&result, input, n);
        benchmark::DoNotOptimize(result);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    
    delete[] input;
}

BENCHMARK(BM_Volk32fAccumulatorS32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
