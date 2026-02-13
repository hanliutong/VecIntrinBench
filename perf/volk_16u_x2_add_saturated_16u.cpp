#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <cstdint>

extern void volk_16u_x2_add_saturated_16u(uint16_t* outVector,
                                           const uint16_t* inVectorA,
                                           const uint16_t* inVectorB,
                                           unsigned int num_points);

static void BM_V16uX2AddSaturated16u(benchmark::State& state)
{
    int n = state.range(0);
    auto a = sequence_vector<uint16_t>(n);
    auto b = sequence_vector<uint16_t>(n);
    auto result = sequence_vector<uint16_t>(n);
    for (auto _ : state) {
        volk_16u_x2_add_saturated_16u(result.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(result.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16uX2AddSaturated16u)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});
