#include "perf_test.h"

extern uint32_t zlib_adler32(uint32_t adler, const uint8_t *buf, size_t len);

static void BM_ZlibAdler32(benchmark::State& state) {
    const size_t len = state.range(0);
    auto buf = sequence_vector<uint8_t>(len);
    uint32_t adler = 1;
    
    for (auto _ : state) {
        uint32_t result = zlib_adler32(adler, buf.data(), len);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * len);
    state.SetBytesProcessed(state.iterations() * len);
}

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/64B")
    ->Arg(64)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(10000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/256B")
    ->Arg(256)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(10000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/1KB")
    ->Arg(1024)
    ->Unit(benchmark::kNanosecond)
    ->Iterations(10000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/4KB")
    ->Arg(4096)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(10000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/16KB")
    ->Arg(16384)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(5000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/64KB")
    ->Arg(65536)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/256KB")
    ->Arg(262144)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(500)
    ->Repetitions(3);

BENCHMARK(BM_ZlibAdler32)
    ->Name("zlib_adler32/1MB")
    ->Arg(1048576)
    ->Unit(benchmark::kMillisecond)
    ->Iterations(100)
    ->Repetitions(3);
