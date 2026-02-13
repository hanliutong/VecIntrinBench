#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_deinterleave_imag_32f(float* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points);

static void BM_volk_32fc_deinterleave_imag_32f(benchmark::State& state)
{
    int n = state.range(0);
    std::vector<lv_32fc_t> input = sequence_vector<lv_32fc_t>(n);
    std::vector<float> output(n);

    for (auto _ : state) {
        volk_32fc_deinterleave_imag_32f(output.data(), input.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_volk_32fc_deinterleave_imag_32f)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});