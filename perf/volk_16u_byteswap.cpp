#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <cstdint>

extern void volk_16u_byteswap(uint16_t* intsToSwap, unsigned int num_points);

static void BM_V16uByteswap(benchmark::State& state)
{
    int n = state.range(0);
    auto data = sequence_vector<uint16_t>(n);
    for (auto _ : state) {
        volk_16u_byteswap(data.data(), n);
        benchmark::DoNotOptimize(data.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16uByteswap)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});
