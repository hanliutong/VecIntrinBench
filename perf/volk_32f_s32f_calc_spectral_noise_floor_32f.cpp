#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

extern void volk_32f_s32f_calc_spectral_noise_floor_32f(float* noiseFloorAmplitude,
                                                        const float* realDataPoints,
                                                        const float spectralExclusionValue,
                                                        const unsigned int num_points);

static void BM_Volk32fS32fCalcSpectralNoiseFloor32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    float output;
    float exclusion = 10.0f;
    
    for (int i = 0; i < n; i++) {
        input[i] = 10.0f + static_cast<float>(rand() % 100) / 10.0f;
    }
    
    for (auto _ : state) {
        volk_32f_s32f_calc_spectral_noise_floor_32f(&output, input.data(), exclusion, n);
        benchmark::DoNotOptimize(output);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fCalcSpectralNoiseFloor32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
