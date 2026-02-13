#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <inttypes.h>
extern void volk_16i_s32f_convert_32f(float* outputVector, const int16_t* inputVector, const float scalar, unsigned int num_points);

static void BM_V16iS32fConvert32f(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<int16_t>(n);
    auto output = sequence_vector<float>(n);
    float scalar = 100.0f;
    
    for (auto _ : state) {
        volk_16i_s32f_convert_32f(output.data(), input.data(), scalar, n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16iS32fConvert32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
