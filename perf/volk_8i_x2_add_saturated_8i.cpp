#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_8i_x2_add_saturated_8i(int8_t* outVector, const int8_t* inVectorA, const int8_t* inVectorB, unsigned int num_points);

static void BM_V8iX2AddSaturated8i(benchmark::State& state) {
    int n = state.range(0);
    auto a = sequence_vector<int8_t>(n);
    auto b = sequence_vector<int8_t>(n);
    std::vector<int8_t> result(n);
    
    for (auto _ : state) {
        volk_8i_x2_add_saturated_8i(result.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * 3 * sizeof(int8_t));
}

BENCHMARK(BM_V8iX2AddSaturated8i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
