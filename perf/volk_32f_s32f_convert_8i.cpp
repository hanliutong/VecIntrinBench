#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern void volk_32f_s32f_convert_8i(int8_t* outputVector,
                                     const float* inputVector,
                                     const float scalar,
                                     unsigned int num_points);

static void BM_Volk32fS32fConvert8i(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    std::vector<int8_t> output(n);
    float scalar = 1.0f;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>((i % 200) - 100);
    }
    
    for (auto _ : state) {
        volk_32f_s32f_convert_8i(output.data(), input.data(), scalar, n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fConvert8i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
