#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

void volk_32f_s32f_x2_convert_8u(uint8_t* outputVector,
                                  const float* inputVector,
                                  const float scale,
                                  const float bias,
                                  unsigned int num_points);

static void BM_Volk32fS32fX2Convert8u(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> input(n);
    std::vector<uint8_t> output(n);
    
    for (int i = 0; i < n; i++) {
        input[i] = static_cast<float>(i % 256) / 256.0f;
    }
    
    for (auto _ : state) {
        volk_32f_s32f_x2_convert_8u(output.data(), input.data(), 128.0f, 128.0f, n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fS32fX2Convert8u)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
