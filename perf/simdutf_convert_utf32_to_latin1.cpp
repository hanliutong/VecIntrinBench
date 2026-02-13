#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_latin1(const char32_t *buf, size_t len, char *latin1_output);

static void BM_ConvertUtf32ToLatin1_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, U'A');
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToLatin1_HighBit(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = 0x000000C0 + (i % 64);
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToLatin1_Mixed(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = (i % 2 == 0) ? U'A' : 0x000000E9;
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

BENCHMARK(BM_ConvertUtf32ToLatin1_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToLatin1_HighBit)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToLatin1_Mixed)->Range(16, 1 << 20);

