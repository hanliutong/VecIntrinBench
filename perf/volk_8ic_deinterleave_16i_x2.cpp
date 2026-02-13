#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_8ic_deinterleave_16i_x2(int16_t* iBuffer, int16_t* qBuffer, const int8_t* complexVector, unsigned int num_points);

static void BM_V8icDeinterleave16iX2(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<int8_t>(n * 2);
    std::vector<int16_t> i_out(n), q_out(n);
    
    for (auto _ : state) {
        volk_8ic_deinterleave_16i_x2(i_out.data(), q_out.data(), input.data(), n);
        benchmark::DoNotOptimize(i_out.data());
        benchmark::DoNotOptimize(q_out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (2 * sizeof(int8_t) + 2 * sizeof(int16_t)));
}

BENCHMARK(BM_V8icDeinterleave16iX2)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
