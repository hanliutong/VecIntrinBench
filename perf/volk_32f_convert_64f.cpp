#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_convert_64f(double* outputVector, const float* inputVector, unsigned int num_points);

static void BM_Volk32fConvert64f(benchmark::State& state) {
    int n = state.range(0);
    float* in = new float[n];
    double* out = new double[n];
    
    for (int i = 0; i < n; i++) {
        in[i] = static_cast<float>(i) * 0.1f;
    }
    
    for (auto _ : state) {
        volk_32f_convert_64f(out, in, n);
        benchmark::DoNotOptimize(out);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    
    delete[] in;
    delete[] out;
}

BENCHMARK(BM_Volk32fConvert64f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
