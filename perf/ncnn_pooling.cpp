#include "perf_test.h"
#include <vector>
#include <cstdlib>

extern void pooling(float* data, float* out_data, int w, int h, int channels,
                    int kernel_w, int kernel_h, int stride_w, int stride_h, int pooling_type);

enum
{
    PoolMethod_MAX = 0,
    PoolMethod_AVE = 1
};

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)(i % 100) / 10.f - 5.f;    }
    return v;
}

static void BM_Pooling(benchmark::State& state)
{
    const int w         = state.range(0);
    const int h         = state.range(1);
    const int channels  = state.range(2);
    const int kernel_w  = state.range(3);
    const int kernel_h  = state.range(4);
    const int stride_w  = state.range(5);
    const int stride_h  = state.range(6);
    const int pooling_type = state.range(7);

    constexpr int elempack = 4;

    const int in_size  = w * h * channels * elempack;
    const int outw     = (w - kernel_w) / stride_w + 1;
    const int outh     = (h - kernel_h) / stride_h + 1;
    const int out_size = outw * outh * channels * elempack;

    auto input  = sequence_vector<float>(in_size);
    std::vector<float> output(out_size, 0.f);

    for (auto _ : state)
    {
        pooling(input.data(), output.data(), w, h, channels,
                kernel_w, kernel_h, stride_w, stride_h, pooling_type);

        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Pooling)
    ->Name("Pooling")
    ->Args({8, 8, 8, 2, 2, 2, 2, PoolMethod_MAX})
    ->Args({8, 8, 8, 3, 3, 1, 1, PoolMethod_AVE})
    ->Args({32, 32, 16, 2, 2, 2, 2, PoolMethod_MAX})
    ->Args({32, 32, 16, 3, 3, 1, 1, PoolMethod_AVE})
    ->Args({56, 56, 32, 2, 2, 2, 2, PoolMethod_MAX})
    ->Args({56, 56, 32, 3, 3, 1, 1, PoolMethod_AVE})
    ->Args({112, 112, 16, 2, 2, 2, 2, PoolMethod_MAX})
    ->Args({224, 224, 8, 2, 2, 2, 2, PoolMethod_MAX})
    ->Args({224, 224, 8, 3, 3, 1, 1, PoolMethod_AVE})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
