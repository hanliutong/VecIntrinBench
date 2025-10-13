#include "perf_test.h"
extern void quantize(short *coef_block, short *divisors, short *workspace);

static void BM_JpegQuantize(benchmark::State& state) {
    const int num_blocks = state.range(0);
    short quant_table[64] = {
        16, 11, 10, 16, 24, 40, 51, 61,
        12, 12, 14, 19, 26, 58, 60, 55,
        14, 13, 16, 24, 40, 57, 69, 56,
        14, 17, 22, 29, 51, 87, 80, 62,
        18, 22, 37, 56, 68, 109, 103, 77,
        24, 35, 55, 64, 81, 104, 113, 92,
        49, 64, 78, 87, 103, 121, 120, 101,
        72, 92, 95, 98, 112, 100, 103, 99
    };
    std::vector<short> dct_blocks(num_blocks * 64);
    std::vector<short> workspace(num_blocks * 64);
    for (int block = 0; block < num_blocks; block++) {
        for (int i = 0; i < 64; i++) {
            dct_blocks[block * 64 + i] = (short)((block * 16 + i * 8) % 1024 - 512);
        }
    }
    
    for (auto _ : state) {
        for (int block = 0; block < num_blocks; block++) {
            quantize(&dct_blocks[block * 64], quant_table, &workspace[block * 64]);
        }
        benchmark::DoNotOptimize(workspace.data());
    }
    
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * num_blocks);
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * num_blocks * 64 * sizeof(short));
}

BENCHMARK(BM_JpegQuantize)
    ->Name("quantize")
    ->RangeMultiplier(4)
    ->Range(64, 4096)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
