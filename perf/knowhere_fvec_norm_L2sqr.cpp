#include "perf_test.h"

extern float fvec_norm_L2sqr(const float* x, size_t d);

static void BM_FvecNormL2sqr(benchmark::State& state) {
    size_t d = state.range(0);
    std::vector<float> x = sequence_vector<float>(d);
    
    for (auto _ : state) {
        float result = fvec_norm_L2sqr(x.data(), d);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * d);
}

BENCHMARK(BM_FvecNormL2sqr)->Arg(128)->Arg(256)->Arg(512)->Arg(1024);
