#include "perf_test.h"
#include <vector>
#include <cstdlib>

extern void softmax(float* data, int w, int h, int channels, int d, int positive_axis);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)(i % 10 - 5);    }
    return v;
}

static void BM_Softmax(benchmark::State& state) {
    const int w = state.range(0);
    const int h = state.range(1);
    const int c = state.range(2);
    const int d = state.range(3);
    const int axis = state.range(4);

    int total = w * h * c * d;
    std::vector<float> data = sequence_vector<float>(total);

    for (auto _ : state) {
        std::vector<float> buf = data;        softmax(buf.data(), w, h, c, d, axis);

        benchmark::DoNotOptimize(buf.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Softmax)
    ->Name("Softmax")
    ->Args({1000, 1, 1, 1, 0})
    ->Args({3200, 128, 32, 1, 0})
    ->Args({80, 80, 80, 1, 2})
    ->Args({512, 512, 64, 1, 1})
    ->Args({16, 16, 3, 1, 2})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(50)
    ->Repetitions(3);
