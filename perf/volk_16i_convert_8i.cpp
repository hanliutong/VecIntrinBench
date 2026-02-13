#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <inttypes.h>
extern void volk_16i_convert_8i(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points);

static void BM_V16iConvert8i(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<int16_t>(n);
    auto output = sequence_vector<int8_t>(n);
    
    for (auto _ : state) {
        volk_16i_convert_8i(output.data(), input.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16iConvert8i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
