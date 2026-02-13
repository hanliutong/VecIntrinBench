#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_expfast_32f(float* bVector, const float* aVector, unsigned int num_points);

static void BM_Volk32fExpfast32f(benchmark::State& state) {
    int n = state.range(0);
    float* in = new float[n];
    float* out = new float[n];
    
    for (int i = 0; i < n; i++) {
        in[i] = static_cast<float>(i % 100) * 0.01f - 0.5f;
    }
    
    for (auto _ : state) {
        volk_32f_expfast_32f(out, in, n);
        benchmark::DoNotOptimize(out);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    
    delete[] in;
    delete[] out;
}

BENCHMARK(BM_Volk32fExpfast32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
