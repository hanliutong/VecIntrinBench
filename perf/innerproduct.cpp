#include "perf_test.h"
#include <vector>
#include <cstdlib>

extern void innerproduct(float* in_data, float* weight_data, float* bias_data,
                         float* out_data, int num_output, int size);

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10);    }
    return v;
}

static void BM_InnerProduct(benchmark::State& state) {
    const int num_output = state.range(0);
    const int size = state.range(1);

    std::vector<float> input = sequence_vector<float>(size);
    std::vector<float> weight = sequence_vector<float>(num_output * size);
    std::vector<float> bias = sequence_vector<float>(num_output);
    std::vector<float> output(num_output, 0.f);

    for (auto _ : state) {
        innerproduct(input.data(), weight.data(), bias.data(), output.data(), num_output, size);

        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_InnerProduct)
    ->Name("InnerProduct")
    ->Args({32, 16})
    ->Args({32, 64})
    ->Args({64, 128})
    ->Args({128, 69})
    ->Args({256, 133})
    ->Args({56, 128})
    ->Args({28*28, 9})
    ->Args({192, 17})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
