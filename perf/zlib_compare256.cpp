#include "perf_test.h"

extern uint32_t zlib_compare256(const uint8_t *src0, const uint8_t *src1);

static void BM_ZlibCompare256_Match(benchmark::State& state) {
    auto buf0 = sequence_vector<uint8_t>(256);
    auto buf1 = sequence_vector<uint8_t>(256);
    
    for (auto _ : state) {
        uint32_t result = zlib_compare256(buf0.data(), buf1.data());
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * 256);
}

static void BM_ZlibCompare256_DifferFirst(benchmark::State& state) {
    auto buf0 = sequence_vector<uint8_t>(256);
    auto buf1 = sequence_vector<uint8_t>(256);
    buf1[0] = ~buf1[0];
    
    for (auto _ : state) {
        uint32_t result = zlib_compare256(buf0.data(), buf1.data());
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * 256);
}

static void BM_ZlibCompare256_DifferMiddle(benchmark::State& state) {
    auto buf0 = sequence_vector<uint8_t>(256);
    auto buf1 = sequence_vector<uint8_t>(256);
    buf1[128] = ~buf1[128];
    
    for (auto _ : state) {
        uint32_t result = zlib_compare256(buf0.data(), buf1.data());
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * 256);
}

static void BM_ZlibCompare256_DifferLast(benchmark::State& state) {
    auto buf0 = sequence_vector<uint8_t>(256);
    auto buf1 = sequence_vector<uint8_t>(256);
    buf1[255] = ~buf1[255];
    
    for (auto _ : state) {
        uint32_t result = zlib_compare256(buf0.data(), buf1.data());
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    
    state.SetItemsProcessed(state.iterations() * 256);
}

BENCHMARK(BM_ZlibCompare256_Match)
    ->Name("zlib_compare256/FullMatch")
    ->Unit(benchmark::kNanosecond)
    ->Iterations(100000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibCompare256_DifferFirst)
    ->Name("zlib_compare256/DifferFirst")
    ->Unit(benchmark::kNanosecond)
    ->Iterations(100000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibCompare256_DifferMiddle)
    ->Name("zlib_compare256/DifferMiddle")
    ->Unit(benchmark::kNanosecond)
    ->Iterations(100000)
    ->Repetitions(3);

BENCHMARK(BM_ZlibCompare256_DifferLast)
    ->Name("zlib_compare256/DifferLast")
    ->Unit(benchmark::kNanosecond)
    ->Iterations(100000)
    ->Repetitions(3);
