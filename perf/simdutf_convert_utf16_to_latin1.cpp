#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf16_to_latin1(const char16_t *buf, size_t len, char *latin1_output);

static void BM_ConvertUtf16ToLatin1_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input(size, u'A');
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char16_t));
}

static void BM_ConvertUtf16ToLatin1_HighBit(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = 0x00C0 + (i % 64);
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char16_t));
}

static void BM_ConvertUtf16ToLatin1_Mixed(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = (i % 2 == 0) ? u'A' : 0x00E9;
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char16_t));
}

BENCHMARK(BM_ConvertUtf16ToLatin1_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf16ToLatin1_HighBit)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf16ToLatin1_Mixed)->Range(16, 1 << 20);

