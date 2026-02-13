#include "perf_test.h"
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


#include <benchmark/benchmark.h>
#include <cstdint>

extern void volk_16ic_x2_multiply_16ic(lv_16sc_t* result,
                                        const lv_16sc_t* in_a,
                                        const lv_16sc_t* in_b,
                                        unsigned int num_points);

static void BM_V16icX2Multiply16ic(benchmark::State& state)
{
    int n = state.range(0);
    auto a = sequence_vector<lv_16sc_t>(n);
    auto b = sequence_vector<lv_16sc_t>(n);
    auto result = sequence_vector<lv_16sc_t>(n);
    for (auto _ : state) {
        volk_16ic_x2_multiply_16ic(result.data(), a.data(), b.data(), n);
        benchmark::DoNotOptimize(result.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16icX2Multiply16ic)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});
