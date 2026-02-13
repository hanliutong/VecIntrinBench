#include <benchmark/benchmark.h>
#include <vector>

extern void unaryop_log10(const float* src, float* dst, int size);

static void BM_UnaryOpLog10(benchmark::State& state)
{
    int size = state.range(0);
    std::vector<float> src(size);
    std::vector<float> dst(size);
    
    for (auto& v : src)
        v = (static_cast<float>(rand()) / RAND_MAX) * (10.f - (0.1f)) + (0.1f);
    
    for (auto _ : state)
    {
        unaryop_log10(src.data(), dst.data(), size);
        benchmark::DoNotOptimize(dst.data());
    }
    
    state.SetBytesProcessed(state.iterations() * size * sizeof(float) * 2);
}

BENCHMARK(BM_UnaryOpLog10)->Arg(256)->Arg(512)->Arg(1024)->Arg(2048)->Arg(4096);

