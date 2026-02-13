#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_x2_divide_32f(float* cVector, const float* aVector, const float* bVector, unsigned int num_points);

static void BM_Volk32fX2Divide32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> a = sequence_vector<float>(n);
    std::vector<float> b = sequence_vector<float>(n);
    // Avoid division by zero
    for (int i = 0; i < n; i++) {
        if (b[i] == 0.0f) b[i] = 1.0f;
    }
    std::vector<float> c(n);
    
    for (auto _ : state) {
        volk_32f_x2_divide_32f(c.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(c.data());
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * 3 * sizeof(float));
}

BENCHMARK(BM_Volk32fX2Divide32f)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});

