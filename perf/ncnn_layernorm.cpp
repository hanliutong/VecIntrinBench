#include "perf_test.h"
#include <vector>
#include <cstdlib>

extern void layernorm(float* ptr, int size, float eps, const float* gamma_data, const float* beta_data);

template <typename T>
std::vector<T> random_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((rand() % 200) - 100) / 10.0;
    }
    return v;
}

static void BM_LayerNorm(benchmark::State& state) {
    const int size = state.range(0);
    auto data = random_vector<float>(size);
    auto gamma = random_vector<float>(size);
    auto beta = random_vector<float>(size);

    for (auto _ : state) {
        layernorm(data.data(), size, 1e-5f, gamma.data(), beta.data());
        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_LayerNorm)
    ->Name("LayerNorm")
    ->Args({128})
    ->Args({256})
    ->Args({512})
    ->Args({1024})
    ->Args({2048})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
