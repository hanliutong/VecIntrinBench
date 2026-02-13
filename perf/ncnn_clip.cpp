#include "perf_test.h"
#include <vector>

extern void clip(float* data, int channels, int size, float min, float max);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; ++i)
    {
        v[i] = static_cast<T>((i % 20) - 10);    }
    return v;
}

static void BM_Clip(benchmark::State& state) {
    const int channels = state.range(0);
    const int size     = state.range(1);
    const float min_val = -1.f;
    const float max_val = 1.f;

    auto data = sequence_vector<float>(channels * size);

    for (auto _ : state) {
        clip(data.data(), channels, size, min_val, max_val);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Clip)
    ->Name("Clip")
    ->Args({1, 1024})
    ->Args({1, 8192})
    ->Args({16, 32*32})    ->Args({32, 64*64})    ->Args({64, 56*56})    ->Args({128, 56*56})    ->Args({256, 28*28})    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);
