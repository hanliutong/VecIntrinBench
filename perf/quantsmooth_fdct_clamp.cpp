#include "perf_test.h"

extern void quantsmooth_fdct_clamp(short* coef, const unsigned short* quantval, const float* buf, int n);

static void BM_QuantsmoothFdctClamp(benchmark::State& state) {
    const int n = 8;
    const int size = n * n;
    
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = (i % 5) - 2;
        quantval[i] = 16;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = (float)(i % 7) - 3.0f;
    }
    
    for (auto _ : state) {
        quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
        benchmark::DoNotOptimize(coef.data());
        benchmark::ClobberMemory();
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * size * sizeof(short));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * size);
}

static void BM_QuantsmoothFdctClampPatterns(benchmark::State& state) {
    const int n = 8;
    const int size = n * n;
    const int pattern = state.range(0);
    
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        switch (pattern) {
        case 0:
            coef[i] = 0;
            buf[i] = 0.0f;
            break;
        case 1:
            coef[i] = 10;
            buf[i] = 10.0f;
            break;
        case 2:
            coef[i] = -10;
            buf[i] = -10.0f;
            break;
        case 3:
        default:
            coef[i] = (i % 2) ? 5 : -5;
            buf[i] = (i % 2) ? 7.5f : -7.5f;
            break;
        }
        quantval[i] = 8 + (i % 8);
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
    }
    
    for (auto _ : state) {
        quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
        benchmark::DoNotOptimize(coef.data());
        benchmark::ClobberMemory();
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * size * sizeof(short));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * size);
}

BENCHMARK(BM_QuantsmoothFdctClamp)
    ->Name("quantsmooth_fdct_clamp")
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);

BENCHMARK(BM_QuantsmoothFdctClampPatterns)
    ->Name("quantsmooth_fdct_clamp/Patterns")
    ->Arg(0)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);
