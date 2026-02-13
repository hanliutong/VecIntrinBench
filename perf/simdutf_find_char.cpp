#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern const char *simdutf_find_char(const char *start, const char *end, char character);

static void BM_FindChar_Found_Early(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char> data(size, 'a');
    data[10] = 'X';
    
    for (auto _ : state) {
        const char *result = simdutf_find_char(data.data(), data.data() + size, 'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size));
}

static void BM_FindChar_Found_Middle(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char> data(size, 'a');
    data[size / 2] = 'X';
    
    for (auto _ : state) {
        const char *result = simdutf_find_char(data.data(), data.data() + size, 'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size));
}

static void BM_FindChar_Found_Late(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char> data(size, 'a');
    data[size - 10] = 'X';
    
    for (auto _ : state) {
        const char *result = simdutf_find_char(data.data(), data.data() + size, 'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size));
}

static void BM_FindChar_NotFound(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char> data(size, 'a');
    
    for (auto _ : state) {
        const char *result = simdutf_find_char(data.data(), data.data() + size, 'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size));
}

BENCHMARK(BM_FindChar_Found_Early)->Range(64, 1<<20);
BENCHMARK(BM_FindChar_Found_Middle)->Range(64, 1<<20);
BENCHMARK(BM_FindChar_Found_Late)->Range(64, 1<<20);
BENCHMARK(BM_FindChar_NotFound)->Range(64, 1<<20);
