#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_s32f_multiply_32f(float* cVector, const float* aVector, const float scalar, unsigned int num_points);

static void BM_Volk32fS32fMultiply32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> a = sequence_vector<float>(n);
    std::vector<float> c(n);
    float scalar = 3.14f;
    
    for (auto _ : state) {
        volk_32f_s32f_multiply_32f(c.data(), a.data(), scalar, n);
        benchmark::DoNotOptimize(c.data());
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * 2 * sizeof(float));
}

BENCHMARK(BM_Volk32fS32fMultiply32f)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});

