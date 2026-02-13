#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_stddev_and_mean_32f_x2(float* stddev,
                                      float* mean,
                                      const float* inputBuffer,
                                      unsigned int num_points);

static void BM_Volk32fStddevAndMean32fX2(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    float stddev, mean;
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i);
    }
    
    for (auto _ : state) {
        volk_32f_stddev_and_mean_32f_x2(&stddev, &mean, input.data(), n);
        benchmark::DoNotOptimize(stddev);
        benchmark::DoNotOptimize(mean);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fStddevAndMean32fX2)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
