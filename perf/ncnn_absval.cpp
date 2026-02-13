#include "perf_test.h"
#include <vector>
#include <cstdlib>
#include <cmath>


extern void absval(float* data, int channels, int size);


template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10); 
    }
    return v;
}


static void BM_AbsVal(benchmark::State& state) {
    const int channels = state.range(0);
    const int size = state.range(1);

    auto data = sequence_vector<float>(channels * size);

    for (auto _ : state) {
        absval(data.data(), channels, size);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}


BENCHMARK(BM_AbsVal)
    ->Name("AbsVal")
    
    ->Args({1, 1024})
    ->Args({1, 8192})
    
    ->Args({16, 1024})
    ->Args({32, 2048})
    
    ->Args({64, 4096})
    ->Args({128, 4096})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
