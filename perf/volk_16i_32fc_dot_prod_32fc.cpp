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


extern void volk_16i_32fc_dot_prod_32fc(lv_32fc_t* result, const short* input, const lv_32fc_t* taps, unsigned int num_points);

static void BM_V16i32fcDotProd32fc(benchmark::State& state) {
    int n = state.range(0);
    auto input = sequence_vector<short>(n);
    auto taps = sequence_vector<lv_32fc_t>(n);
    lv_32fc_t result;
    
    for (auto _ : state) {
        volk_16i_32fc_dot_prod_32fc(&result, input.data(), taps.data(), n);
        benchmark::DoNotOptimize(&result);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16i32fcDotProd32fc)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024})->Args({2048})->Args({4096});
