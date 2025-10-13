#include "perf_test.h"
#include <vector>
#include <algorithm>

extern void eltwise(std::vector<float*> data_vec, float* out_data,
                    int channels, int size, int op_type, float* alpha);

#define Operation_PROD 0
#define Operation_SUM  1
#define Operation_MAX  2

template <typename T>
std::vector<T> sequence_vector(int n)
{
    std::vector<T> v(n);
    for (int i = 0; i < n; i++)
    {
        v[i] = (T)((i % 20) - 10);    }
    return v;
}

static void BM_Eltwise(benchmark::State& state) {
    const int channels   = state.range(0);
    const int h          = state.range(1);
    const int w          = state.range(2);
    const int num_inputs = state.range(3);
    const int op_type    = state.range(4);
    const int size = h * w;
    const int total = channels * size;

    std::vector<std::vector<float>> inputs(num_inputs);
    for (int k = 0; k < num_inputs; k++)
        inputs[k] = sequence_vector<float>(total);

    std::vector<float*> ptrs(num_inputs);
    for (int k = 0; k < num_inputs; k++)
        ptrs[k] = inputs[k].data();

    std::vector<float> output(total, 0.f);

    std::vector<float> alpha(num_inputs, 1.f);

    for (auto _ : state) {
        eltwise(ptrs, output.data(), channels, size, op_type, alpha.data());

        benchmark::DoNotOptimize(output.data());
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Small_PROD")
    ->Args({16, 16, 16, 2, Operation_PROD})
    ->Args({16, 16, 16, 3, Operation_PROD})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Small_SUM")
    ->Args({16, 16, 16, 2, Operation_SUM})
    ->Args({16, 16, 16, 3, Operation_SUM})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Small_MAX")
    ->Args({16, 16, 16, 2, Operation_MAX})
    ->Args({16, 16, 16, 3, Operation_MAX})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Mid_PROD")
    ->Args({32, 56, 56, 2, Operation_PROD})
    ->Args({32, 56, 56, 3, Operation_PROD})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Mid_SUM")
    ->Args({32, 56, 56, 2, Operation_SUM})
    ->Args({32, 56, 56, 3, Operation_SUM})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Mid_MAX")
    ->Args({32, 56, 56, 2, Operation_MAX})
    ->Args({32, 56, 56, 3, Operation_MAX})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Large_PROD")
    ->Args({64, 128, 128, 2, Operation_PROD})
    ->Args({64, 128, 128, 4, Operation_PROD})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Large_SUM")
    ->Args({64, 128, 128, 2, Operation_SUM})
    ->Args({64, 128, 128, 4, Operation_SUM})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(300)
    ->Repetitions(3);

BENCHMARK(BM_Eltwise)
    ->Name("Eltwise/Large_MAX")
    ->Args({64, 128, 128, 2, Operation_MAX})
    ->Args({64, 128, 128, 4, Operation_MAX})
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

