#include <benchmark/benchmark.h>
#include <vector>
#include <cstdlib>
#include <ctime>

extern void batchnorm(float* data, float* a_data, float* b_data, int channels, int h, int w);

inline std::vector<float> RandomData(int channels, int h, int w)
{
    std::vector<float> data(channels * h * w);
    for (auto& v : data)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 10.f;    }
    return data;
}

inline std::vector<float> RandomAB(int size)
{
    std::vector<float> ab(size);
    for (auto& v : ab)
    {
        v = (float(rand()) / RAND_MAX - 0.5f) * 2.f;    }
    return ab;
}

static void BM_BatchNorm(benchmark::State& state) {
    const int channels = state.range(0);
    const int h = state.range(1);
    const int w = state.range(2);

    auto data = RandomData(channels, h, w);
    auto a_data = RandomAB(channels == 1 ? h : channels);
    auto b_data = RandomAB(channels == 1 ? h : channels);

    for (auto _ : state) {
        batchnorm(data.data(), a_data.data(), b_data.data(), channels, h, w);

        benchmark::DoNotOptimize(data.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_BatchNorm)
    ->Name("BatchNorm")
    ->Args({1, 1, 128})
    ->Args({1, 1, 512})
    ->Args({1, 15, 24})
    ->Args({1, 17, 32})
    ->Args({1, 19, 16})
    ->Args({16, 8, 8})
    ->Args({32, 16, 16})
    ->Args({64, 32, 32})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
