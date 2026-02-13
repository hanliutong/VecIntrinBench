#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_accumulator_s32fc(lv_32fc_t* result,
                                         const lv_32fc_t* inputBuffer,
                                         unsigned int num_points);

static void BM_volk_32fc_accumulator_s32fc(benchmark::State& state)
{
    int n = state.range(0);
    std::vector<lv_32fc_t> input = sequence_vector<lv_32fc_t>(n);
    lv_32fc_t result;

    for (auto _ : state) {
        volk_32fc_accumulator_s32fc(&result, input.data(), n);
        benchmark::DoNotOptimize(&result);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_volk_32fc_accumulator_s32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
