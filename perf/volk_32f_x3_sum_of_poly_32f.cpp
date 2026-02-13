#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <vector>

void volk_32f_x3_sum_of_poly_32f(float* target, float* src0, float* center_point_array, float* cutoff, unsigned int num_points);

static void BM_Volk32fX3SumOfPoly32f(benchmark::State& state) {
    int n = state.range(0);
    std::vector<float> src(n);
    std::vector<float> coeffs = {1.0f, 0.5f, 0.1f, 0.01f, 2.0f};
    float cutoff = 1.0f;
    float result;
    
    for (int i = 0; i < n; i++) {
        src[i] = static_cast<float>(i) * 0.1f;
    }
    
    for (auto _ : state) {
        volk_32f_x3_sum_of_poly_32f(&result, src.data(), coeffs.data(), &cutoff, n);
        benchmark::DoNotOptimize(result);
    }
    
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_Volk32fX3SumOfPoly32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
