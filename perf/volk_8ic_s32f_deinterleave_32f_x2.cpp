#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_8ic_s32f_deinterleave_32f_x2(float* iBuffer, float* qBuffer, const int8_t* complexVector, const float scalar, unsigned int num_points);

static void BM_V8icS32fDeinterleave32fX2(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<int8_t>(n * 2);
    std::vector<float> i_out(n), q_out(n);
    float scalar = 128.0f;
    
    for (auto _ : state) {
        volk_8ic_s32f_deinterleave_32f_x2(i_out.data(), q_out.data(), input.data(), scalar, n);
        benchmark::DoNotOptimize(i_out.data());
        benchmark::DoNotOptimize(q_out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
    state.SetBytesProcessed(state.iterations() * n * (2 * sizeof(int8_t) + 2 * sizeof(float)));
}

BENCHMARK(BM_V8icS32fDeinterleave32fX2)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
