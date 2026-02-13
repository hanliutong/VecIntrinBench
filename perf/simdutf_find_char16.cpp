#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern const char16_t *simdutf_find_char16(const char16_t *start, const char16_t *end, char16_t character);

static void BM_FindChar16_Found_Early(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char16_t> data(size, u'a');
    data[10] = u'X';
    
    for (auto _ : state) {
        const char16_t *result = simdutf_find_char16(data.data(), data.data() + size, u'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size) * sizeof(char16_t));
}

static void BM_FindChar16_Found_Middle(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char16_t> data(size, u'a');
    data[size / 2] = u'X';
    
    for (auto _ : state) {
        const char16_t *result = simdutf_find_char16(data.data(), data.data() + size, u'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size) * sizeof(char16_t));
}

static void BM_FindChar16_Found_Late(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char16_t> data(size, u'a');
    data[size - 10] = u'X';
    
    for (auto _ : state) {
        const char16_t *result = simdutf_find_char16(data.data(), data.data() + size, u'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size) * sizeof(char16_t));
}

static void BM_FindChar16_NotFound(benchmark::State& state) {
    size_t size = state.range(0);
    std::vector<char16_t> data(size, u'a');
    
    for (auto _ : state) {
        const char16_t *result = simdutf_find_char16(data.data(), data.data() + size, u'X');
        benchmark::DoNotOptimize(result);
    }
    state.SetBytesProcessed(int64_t(state.iterations()) * int64_t(size) * sizeof(char16_t));
}

BENCHMARK(BM_FindChar16_Found_Early)->Range(64, 1<<20);
BENCHMARK(BM_FindChar16_Found_Middle)->Range(64, 1<<20);
BENCHMARK(BM_FindChar16_Found_Late)->Range(64, 1<<20);
BENCHMARK(BM_FindChar16_NotFound)->Range(64, 1<<20);
