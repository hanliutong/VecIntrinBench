#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <cstdint>

extern void volk_32f_binary_slicer_8i(int8_t* cVector, const float* aVector, unsigned int num_points);

static void BM_Volk32fBinarySlicer8i(benchmark::State& state) {
    int n = state.range(0);
    float* in = new float[n];
    int8_t* out = new int8_t[n];
    
    for (int i = 0; i < n; i++) {
        in[i] = static_cast<float>(i % 100) - 50.0f;
    }
    
    for (auto _ : state) {
        volk_32f_binary_slicer_8i(out, in, n);
        benchmark::DoNotOptimize(out);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    
    delete[] in;
    delete[] out;
}

BENCHMARK(BM_Volk32fBinarySlicer8i)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
