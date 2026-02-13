#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_32f_multiply_32fc(lv_32fc_t* cVector,
                                         const lv_32fc_t* aVector,
                                         const float* bVector,
                                         unsigned int num_points);

static void BM_volk_32fc_32f_multiply_32fc(benchmark::State& state)
{
    int n = state.range(0);
    std::vector<lv_32fc_t> a = sequence_vector<lv_32fc_t>(n);
    std::vector<float> b = sequence_vector<float>(n);
    std::vector<lv_32fc_t> output(n);

    for (auto _ : state) {
        volk_32fc_32f_multiply_32fc(output.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_volk_32fc_32f_multiply_32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
