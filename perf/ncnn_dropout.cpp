#include "perf_test.h"
#include <vector>

extern void dropout(float* data, int channels, int size, float scale);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; ++i)
    {
        v[i] = static_cast<T>((i % 20) - 10);    }
    return v;
}

static void BM_Dropout(benchmark::State& state) {
    const int channels = state.range(0);
    const int size     = state.range(1);
    const float scale  = 0.5f;
    auto data = sequence_vector<float>(channels * size);

    for (auto _ : state) {
        dropout(data.data(), channels, size, scale);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Dropout)
    ->Name("Dropout")
    ->Args({1, 1024})
    ->Args({1, 8192})
    ->Args({16, 32*32})    ->Args({32, 64*64})    ->Args({64, 56*56})    ->Args({128, 56*56})    ->Args({256, 28*28})    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);
