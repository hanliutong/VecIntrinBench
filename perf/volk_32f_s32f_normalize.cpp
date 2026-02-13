#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_s32f_normalize(float* vecBuffer, const float scalar, unsigned int num_points);

static void BM_Volk32fS32fNormalize(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> data(n);
    float scalar = 2.0f;
    
    for (int i = 0; i < n; i++) {
        data[i] = static_cast<float>(i);
    }
    
    for (auto _ : state) {
        volk_32f_s32f_normalize(data.data(), scalar, n);
        benchmark::DoNotOptimize(data.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fNormalize)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
