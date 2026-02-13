#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>
#include <cstdint>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<float> lv_32fc_t;

extern void volk_8ic_x2_s32f_multiply_conjugate_32fc(lv_32fc_t* cVector,
                                                       const lv_8sc_t* aVector,
                                                       const lv_8sc_t* bVector,
                                                       const float scalar,
                                                       unsigned int num_points);

static void BM_volk_8ic_x2_s32f_multiply_conjugate_32fc(benchmark::State& state)
{
    int n = state.range(0);
    std::vector<lv_8sc_t> a = sequence_vector<lv_8sc_t>(n);
    std::vector<lv_8sc_t> b = sequence_vector<lv_8sc_t>(n);
    std::vector<lv_32fc_t> output(n);
    float scalar = 127.0f;

    for (auto _ : state) {
        volk_8ic_x2_s32f_multiply_conjugate_32fc(output.data(), a.data(), b.data(), scalar, n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_volk_8ic_x2_s32f_multiply_conjugate_32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
