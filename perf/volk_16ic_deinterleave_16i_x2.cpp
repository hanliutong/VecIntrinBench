#include "perf_test.h"
#include <benchmark/benchmark.h>
#include <complex>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i)
{
    return std::complex<T>(r, i);
}

template <typename T>
inline typename T::value_type lv_creal(const T& x)
{
    return x.real();
}

template <typename T>
inline typename T::value_type lv_cimag(const T& x)
{
    return x.imag();
}

template <typename T>
inline T lv_conj(const T& x)
{
    return std::conj(x);
}


extern void volk_16ic_deinterleave_16i_x2(int16_t* iBuffer, int16_t* qBuffer, const lv_16sc_t* complexVector, unsigned int num_points);

static void BM_V16icDeinterleave16iX2(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<lv_16sc_t>(n);
    auto i_out = sequence_vector<int16_t>(n);
    auto q_out = sequence_vector<int16_t>(n);
    
    for (auto _ : state) {
        volk_16ic_deinterleave_16i_x2(i_out.data(), q_out.data(), input.data(), n);
        benchmark::DoNotOptimize(i_out.data());
        benchmark::DoNotOptimize(q_out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16icDeinterleave16iX2)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
