#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

void volk_32f_x2_s32f_interleave_16ic(int16_t* complexVector, const float* iBuffer, const float* qBuffer, const float scalar, unsigned int num_points);

static void BM_Volk32fX2S32fInterleave16ic(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> i_buf(n);
    std::vector<float> q_buf(n);
    std::vector<int16_t> output(2 * n);
    float scalar = 100.0f;
    
    for (int i = 0; i < n; i++) {
        i_buf[i] = static_cast<float>(i % 100);
        q_buf[i] = static_cast<float>(i % 200);
    }
    
    for (auto _ : state) {
        volk_32f_x2_s32f_interleave_16ic(output.data(), i_buf.data(), q_buf.data(), scalar, n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fX2S32fInterleave16ic)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
