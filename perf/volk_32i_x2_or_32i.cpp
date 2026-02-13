#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32i_x2_or_32i(int32_t* cVector, const int32_t* aVector, const int32_t* bVector, unsigned int num_points);

static void BM_Volk32iX2Or32i(benchmark::State& state) {
    int n = state.range(0);
    std::vector<int32_t> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) {
        a[i] = 0xAAAAAAAA;
        b[i] = 0x55555555;
    }
    for (auto _ : state) {
        volk_32i_x2_or_32i(c.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(c.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}
BENCHMARK(BM_Volk32iX2Or32i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
