#include "perf_test.h"

extern void zlib_slide_hash(uint16_t *table, uint32_t entries, uint16_t wsize);

static void BM_ZlibSlideHash(benchmark::State& state) {
    const uint32_t entries = state.range(0);
    const uint16_t wsize = 32768;
    
    std::vector<uint16_t> table(entries);
    for (uint32_t i = 0; i < entries; i++) {
        table[i] = static_cast<uint16_t>((i * 37 + 17) % 65536);
    }
    
    for (auto _ : state) {
        zlib_slide_hash(table.data(), entries, wsize);
        benchmark::DoNotOptimize(table.data());
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * entries);
}

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/64_entries")
    ->Arg(64)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(100000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/256_entries")
    ->Arg(256)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(50000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/1024_entries")
    ->Arg(1024)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(20000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/4096_entries")
    ->Arg(4096)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(10000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/16384_entries")
    ->Arg(16384)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(5000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/32768_entries")
    ->Arg(32768)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(2000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibSlideHash)
    ->Name("zlib_slide_hash/65536_entries")
    ->Arg(65536)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);
