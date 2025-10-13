#include "perf_test.h"
#include <vector>
#include <cstdlib>
#include <cstring>

extern void flatten(float* data, float* out_data, int size, int channels);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)(i % 17 - 8);    }
    return v;
}

static void BM_Flatten(benchmark::State& state)
{
    const int size = state.range(0);
    const int channels = state.range(1);

    std::vector<float> input = sequence_vector<float>(size * channels);
    std::vector<float> output(size * channels);

    for (auto _ : state)
    {
        flatten(input.data(), output.data(), size, channels);

        benchmark::DoNotOptimize(input.data());
        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
}

//

BENCHMARK(BM_Flatten)
    ->Name("Flatten")
    ->Args({4 * 4, 16})    ->Args({7 * 7, 64})    ->Args({14 * 14, 128})    ->Args({28 * 28, 256})    ->Args({56 * 56, 64})    ->Args({112 * 112, 32})    ->Args({196, 768})    ->Args({512, 1024})    ->Args({1024, 2048})    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

