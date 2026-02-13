#include "perf_test.h"
#include <vector>
#include <cstdlib>

extern void mish(float* data, int channels, int size);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10);    }
    return v;
}

static void BM_Mish(benchmark::State& state) {
    const int channels = state.range(0);
    const int size     = state.range(1);

    auto data = sequence_vector<float>(channels * size);

    for (auto _ : state) {
        mish(data.data(), channels, size);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Mish)
    ->Name("Mish")
    ->Args({1, 1024})
    ->Args({1, 8192})
    ->Args({16, 32*32})    ->Args({32, 64*64})    ->Args({64, 56*56})    ->Args({128, 56*56})    ->Args({256, 28*28})    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);
