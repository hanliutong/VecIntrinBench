#include "perf_test.h"
#include <benchmark/benchmark.h>
extern void volk_8u_x2_add_saturated_8u(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points);

static void BM_V8uX2AddSaturated8u(benchmark::State& state) {
    int n = state.range(0);
    auto a = sequence_vector<uint8_t>(n);
    auto b = sequence_vector<uint8_t>(n);
    auto out = sequence_vector<uint8_t>(n);
    
    for (auto _ : state) {
        volk_8u_x2_add_saturated_8u(out.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V8uX2AddSaturated8u)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
