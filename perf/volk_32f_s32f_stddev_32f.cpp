#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_s32f_stddev_32f(float* stddev,
                               const float* inputBuffer,
                               const float mean,
                               unsigned int num_points);

static void BM_Volk32fS32fStddev32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    float stddev;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i);
    }
    
    float mean = static_cast<float>(n) / 2.0f;
    
    for (auto _ : state) {
        volk_32f_s32f_stddev_32f(&stddev, input.data(), mean, n);
        benchmark::DoNotOptimize(stddev);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fStddev32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
