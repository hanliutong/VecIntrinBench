#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

extern void volk_32f_s32f_32f_fm_detect_32f(float* outputVector,
                                            const float* inputVector,
                                            const float bound,
                                            float* saveValue,
                                            unsigned int num_points);

static void BM_Volk32fS32f32fFmDetect32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    std::vector<float> output(n);
    float saveValue = 0.0f;
    float bound = 3.14159f;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i) * 0.01f;
    }
    
    for (auto _ : state) {
        volk_32f_s32f_32f_fm_detect_32f(output.data(), input.data(), bound, &saveValue, n);
        benchmark::DoNotOptimize(output.data());
        benchmark::DoNotOptimize(saveValue);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32f32fFmDetect32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
