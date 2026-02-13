#include "perf_test.h"

extern void libpng_filter_paeth4(unsigned char *row, const unsigned char *prev_row, int rowbytes);

static void BM_FilterPaeth4(benchmark::State& state) {
    const int rowbytes = state.range(0);
    
    std::vector<unsigned char> row = sequence_vector<unsigned char>(rowbytes);
    std::vector<unsigned char> prev_row = sequence_vector<unsigned char>(rowbytes);
    
    for (auto _ : state) {
        libpng_filter_paeth4(row.data(), prev_row.data(), rowbytes);
        benchmark::DoNotOptimize(row.data());
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * rowbytes);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * rowbytes);
}

BENCHMARK(BM_FilterPaeth4)
    ->Name("libpng_filter_paeth4")
    ->Arg(1024)
    ->Arg(4096)
    ->Arg(16384)
    ->Arg(65536)
    ->Arg(262144)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);
