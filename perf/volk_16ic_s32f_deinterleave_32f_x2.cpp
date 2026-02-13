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

extern void volk_16ic_s32f_deinterleave_32f_x2(float* iBuffer,
                                                float* qBuffer,
                                                const lv_16sc_t* complexVector,
                                                const float scalar,
                                                unsigned int num_points);

static void BM_V16icS32fDeinterleave32fX2(benchmark::State& state)
{
    int n = state.range(0);
    auto input = sequence_vector<lv_16sc_t>(n);
    auto iOut = sequence_vector<float>(n);
    auto qOut = sequence_vector<float>(n);
    float scalar = 100.0f;
    for (auto _ : state) {
        volk_16ic_s32f_deinterleave_32f_x2(iOut.data(), qOut.data(), input.data(), scalar, n);
        benchmark::DoNotOptimize(iOut.data());
        benchmark::DoNotOptimize(qOut.data());
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_V16icS32fDeinterleave32fX2)
    ->Args({64})
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Args({4096});
