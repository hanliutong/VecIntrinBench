#include "perf_test.h"
#include <benchmark/benchmark.h>

extern void volk_32f_64f_multiply_64f(double* cVector, const float* aVector, const double* bVector, unsigned int num_points);

static void BM_Volk32f64fMultiply64f(benchmark::State& state) {
    int n = state.range(0);
    float* a = new float[n];
    double* b = new double[n];
    double* c = new double[n];
    
    for (int i = 0; i < n; i++) {
        a[i] = static_cast<float>(i) * 0.1f;
        b[i] = static_cast<double>(i) * 0.2;
    }
    
    for (auto _ : state) {
        volk_32f_64f_multiply_64f(c, a, b, n);
        benchmark::DoNotOptimize(c);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
    
    delete[] a;
    delete[] b;
    delete[] c;
}

BENCHMARK(BM_Volk32f64fMultiply64f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
