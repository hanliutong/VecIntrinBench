#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <stdint.h>
#include <complex>
#include <cmath>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }
template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }
template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

extern void volk_32fc_s32fc_x2_rotator2_32fc(lv_32fc_t* outVector,
                                              const lv_32fc_t* inVector,
                                              const lv_32fc_t* phase_inc,
                                              lv_32fc_t* phase,
                                              unsigned int num_points);

static void BM_volk_32fc_s32fc_x2_rotator2_32fc(benchmark::State& state)
{
    int n = state.range(0);
    auto input = sequence_vector<lv_32fc_t>(n);
    std::vector<lv_32fc_t> output(n);
    lv_32fc_t phase_inc = lv_cmake(std::cos(0.1f), std::sin(0.1f));
    lv_32fc_t phase = lv_cmake(1.0f, 0.0f);
    
    for (auto _ : state) {
        phase = lv_cmake(1.0f, 0.0f);
        volk_32fc_s32fc_x2_rotator2_32fc(output.data(), input.data(), &phase_inc, &phase, n);
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}
BENCHMARK(BM_volk_32fc_s32fc_x2_rotator2_32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
