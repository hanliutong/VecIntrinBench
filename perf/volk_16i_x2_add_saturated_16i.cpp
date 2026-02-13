#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <inttypes.h>
extern void volk_16i_x2_add_saturated_16i(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points);

static void BM_V16iX2AddSaturated16i(benchmark::State& state) {
    int n = state.range(0);
    auto a = sequence_vector<int16_t>(n);
    auto b = sequence_vector<int16_t>(n);
    auto out = sequence_vector<int16_t>(n);
    
    for (auto _ : state) {
        volk_16i_x2_add_saturated_16i(out.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16iX2AddSaturated16i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
