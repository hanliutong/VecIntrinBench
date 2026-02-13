#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_sqrt_32f(float* cVector, const float* aVector, unsigned int num_points);

static void BM_Volk32fSqrt32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> a = sequence_vector<float>(n);
    // Ensure positive values for sqrt
    for (int i = 0; i < n; i++) {
        a[i] = std::abs(a[i]) + 1.0f;
    }
    std::vector<float> c(n);
    
    for (auto _ : state) {
        volk_32f_sqrt_32f(c.data(), a.data(), n);
        benchmark::DoNotOptimize(c.data());
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * 2 * sizeof(float));
}

BENCHMARK(BM_Volk32fSqrt32f)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});

