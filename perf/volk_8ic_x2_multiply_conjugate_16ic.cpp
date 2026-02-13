#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>
#include <cstdint>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;

extern void volk_8ic_x2_multiply_conjugate_16ic(lv_16sc_t* cVector,
                                                  const lv_8sc_t* aVector,
                                                  const lv_8sc_t* bVector,
                                                  unsigned int num_points);

static void BM_volk_8ic_x2_multiply_conjugate_16ic(benchmark::State& state)
{
    int n = state.range(0);
    std::vector<lv_8sc_t> a = sequence_vector<lv_8sc_t>(n);
    std::vector<lv_8sc_t> b = sequence_vector<lv_8sc_t>(n);
    std::vector<lv_16sc_t> output(n);

    for (auto _ : state) {
        volk_8ic_x2_multiply_conjugate_16ic(output.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_volk_8ic_x2_multiply_conjugate_16ic)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
