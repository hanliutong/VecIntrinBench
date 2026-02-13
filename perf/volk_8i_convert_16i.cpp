#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_8i_convert_16i(int16_t* outputVector, const int8_t* inputVector, unsigned int num_points);

static void BM_V8iConvert16i(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<int8_t>(n);
    std::vector<int16_t> output(n);
    
    for (auto _ : state) {
        volk_8i_convert_16i(output.data(), input.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (sizeof(int8_t) + sizeof(int16_t)));
}

BENCHMARK(BM_V8iConvert16i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
