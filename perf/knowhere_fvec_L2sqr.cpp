#include "perf_test.h"

extern float fvec_L2sqr(const float* x, const float* y, size_t d);

static void BM_FvecL2sqr(benchmark::State& state) {
    size_t d = state.range(0);
    std::vector<float> x = sequence_vector<float>(d);
    std::vector<float> y = sequence_vector<float>(d);
    
    for (auto _ : state) {
        float result = fvec_L2sqr(x.data(), y.data(), d);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * d);
}

BENCHMARK(BM_FvecL2sqr)->Arg(128)->Arg(256)->Arg(512)->Arg(1024);
