#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_s32f_s32f_mod_range_32f(float* outputVector,
                                       const float* inputVector,
                                       const float lower_bound,
                                       const float upper_bound,
                                       unsigned int num_points);

static void BM_Volk32fS32fS32fModRange32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    std::vector<float> output(n);
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i - n/2);
    }
    
    for (auto _ : state) {
        volk_32f_s32f_s32f_mod_range_32f(output.data(), input.data(), -100.0f, 100.0f, n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fS32fModRange32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
