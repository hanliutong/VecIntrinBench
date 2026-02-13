#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf16_to_utf32(const char16_t *buf, size_t len, char32_t *utf32_output);

static void BM_ConvertUtf16ToUtf32_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input(size, u'A');
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_utf32(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char16_t));
}

static void BM_ConvertUtf16ToUtf32_BMP(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input(size, 0x4E2D); // 中
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_utf32(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char16_t));
}

static void BM_ConvertUtf16ToUtf32_SurrogatePairs(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char16_t> input;
    for (size_t i = 0; i < size / 2; i++) {
        input.push_back(0xD83D);
        input.push_back(0xDE00);
    }
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf16_to_utf32(input.data(), input.size(), output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * input.size() * sizeof(char16_t));
}

BENCHMARK(BM_ConvertUtf16ToUtf32_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf16ToUtf32_BMP)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf16ToUtf32_SurrogatePairs)->Range(16, 1 << 20);

