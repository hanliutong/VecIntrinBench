#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32u_byteswap(uint32_t* intsToSwap, unsigned int num_points);

static void BM_Volk32uByteswap(benchmark::State& state) {
    int n = state.range(0);
    std::vector<uint32_t> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = 0x12345678 + i;
    }
    for (auto _ : state) {
        volk_32u_byteswap(data.data(), n);
        benchmark::DoNotOptimize(data.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}
BENCHMARK(BM_Volk32uByteswap)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
