#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern void volk_32f_index_min_16u(uint16_t* target, const float* source, uint32_t num_points);

static void BM_Volk32fIndexMin16u(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    uint16_t output;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(rand()) / RAND_MAX;
    }
    
    for (auto _ : state) {
        volk_32f_index_min_16u(&output, input.data(), n);
        benchmark::DoNotOptimize(output);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fIndexMin16u)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
