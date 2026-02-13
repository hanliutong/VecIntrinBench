#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>
#include <cmath>

void volk_32f_sin_32f(float* bVector, const float* aVector, unsigned int num_points);

static void BM_Volk32fSin32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    std::vector<float> output(n);
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i) * 2.0f * M_PI / static_cast<float>(n);
    }
    
    for (auto _ : state) {
        volk_32f_sin_32f(output.data(), input.data(), n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fSin32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
