#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_x2_pow_32f(float* cVector, const float* bVector, const float* aVector, unsigned int num_points);

static void BM_Volk32fX2Pow32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> output(n);
    
    for (int i = 0; i < n; i++) {
        a[i] = 2.0f + static_cast<float>(i % 10) * 0.1f;
        b[i] = 2.0f;
    }
    
    for (auto _ : state) {
        volk_32f_x2_pow_32f(output.data(), b.data(), a.data(), n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fX2Pow32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
