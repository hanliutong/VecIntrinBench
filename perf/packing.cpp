#include "perf_test.h"
#include <vector>
#include <cstdlib>
#include <cstring>

extern void packing(float* data, float* out_data, int w, int h, int channels, int d, int elempack, int out_elempack);

inline std::vector<float> sequence_vector(int n)
{
    std::vector<float> v(n);
    for (int i = 0; i < n; i++)
        v[i] = static_cast<float>(i);
    return v;
}

static void BM_Packing(benchmark::State& state)
{
    const int w = state.range(0);
    const int h = state.range(1);
    const int c = state.range(2);
    const int d = state.range(3);
    const int elempack = state.range(4);
    const int out_elempack = state.range(5);

    const int total_elems = w * h * c * d * elempack;
    const int out_elems   = w * h * ((c * elempack + out_elempack - 1) / out_elempack) * d * out_elempack;

    std::vector<float> data = sequence_vector(total_elems);
    std::vector<float> out(out_elems, 0.f);

    for (auto _ : state)
    {
        packing(data.data(), out.data(), w, h, c, d, elempack, out_elempack);

        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
}


BENCHMARK(BM_Packing)
    ->Name("Packing")
    ->Args({128, 1, 1, 1, 1, 4})
    ->Args({1024, 1, 1, 1, 4, 1})

    ->Args({64, 64, 1, 1, 1, 4})
    ->Args({128, 28, 1, 1, 4, 1})

    ->Args({56, 56, 64, 1, 1, 4})
    ->Args({28, 28, 128, 1, 4, 1})

    ->Args({16, 16, 32, 8, 1, 4})
    ->Args({8, 8, 64, 16, 4, 1})

    ->Args({224, 224, 8, 1, 1, 4})
    ->Args({224, 224, 64, 1, 4, 1})

    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
