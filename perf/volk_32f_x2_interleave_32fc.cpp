#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_x2_interleave_32fc(float* complexVector, const float* iBuffer, const float* qBuffer, unsigned int num_points);

static void BM_Volk32fX2Interleave32fc(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> i_buf(n);
    std::vector<float> q_buf(n);
    std::vector<float> output(2 * n);
    
    for (int i = 0; i < n; i++) {
        i_buf[i] = static_cast<float>(i);
        q_buf[i] = static_cast<float>(i + 100);
    }
    
    for (auto _ : state) {
        volk_32f_x2_interleave_32fc(output.data(), i_buf.data(), q_buf.data(), n);
        benchmark::DoNotOptimize(output.data());
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fX2Interleave32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
