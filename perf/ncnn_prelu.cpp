#include "perf_test.h"
#include <vector>
#include <cstdlib>
#include <cmath>

extern void prelu(float* data, float* slope_data, int channels, int size, int num_slope);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10);    }
    return v;
}

static void BM_PReLU(benchmark::State& state) {
    const int channels = state.range(0);
    const int h = state.range(1);
    const int w = state.range(2);
    const int num_slope = state.range(3);
    auto data = sequence_vector<float>(channels * h * w);
    auto slope = sequence_vector<float>(num_slope);

    for (auto _ : state) {
        prelu(data.data(), slope.data(), channels, h*w, num_slope);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_PReLU)
    ->Name("PReLU")
    ->Args({16, 16, 16, 1})    ->Args({16, 16, 16, 16})    ->Args({32, 56, 56, 1})
    ->Args({32, 56, 56, 32})
    ->Args({64, 28, 28, 1})
    ->Args({64, 28, 28, 64})
    ->Args({128, 128, 128, 1})
    ->Args({128, 128, 128, 128})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);
