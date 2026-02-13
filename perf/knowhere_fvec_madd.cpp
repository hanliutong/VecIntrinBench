#include "perf_test.h"

extern void fvec_madd(size_t n, const float* a, float bf, const float* b, float* c);

static void BM_FvecMADD(benchmark::State& state) {
    size_t n = state.range(0);
    std::vector<float> a = sequence_vector<float>(n);
    std::vector<float> b = sequence_vector<float>(n);
    std::vector<float> c(n);
    float bf = 2.5f;
    
    for (auto _ : state) {
        fvec_madd(n, a.data(), bf, b.data(), c.data());
        benchmark::DoNotOptimize(c.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * n);
}

BENCHMARK(BM_FvecMADD)->Arg(128)->Arg(256)->Arg(512)->Arg(1024);
