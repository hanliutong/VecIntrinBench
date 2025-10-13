#include "perf_test.h"
#include <vector>
#include <cmath>

extern void instancenorm(float* data, int channels, int size, float* gamma_data, float* beta_data, bool affine, float eps);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10);    }
    return v;
}

static void BM_InstanceNorm(benchmark::State& state) {
    const int channels = state.range(0);
    const int h = state.range(1);
    const int w = state.range(2);
    const bool affine = state.range(3) != 0;
    const float eps = 0.001f;

    const int size = h * w;

    auto data = sequence_vector<float>(channels * size);
    auto gamma = sequence_vector<float>(channels);
    auto beta  = sequence_vector<float>(channels);

    for (auto _ : state) {
        instancenorm(data.data(), channels, size, affine ? gamma.data() : nullptr, affine ? beta.data() : nullptr, affine, eps);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_InstanceNorm)
    ->Name("InstanceNorm")
    ->Args({16, 16, 16, 0})    ->Args({16, 16, 16, 1})    ->Args({32, 56, 56, 0})
    ->Args({32, 56, 56, 1})
    ->Args({64, 28, 28, 0})
    ->Args({64, 28, 28, 1})
    ->Args({128, 128, 128, 0})
    ->Args({128, 128, 128, 1})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
