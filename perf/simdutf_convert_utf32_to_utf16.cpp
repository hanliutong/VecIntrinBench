#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_utf16(const char32_t *buf, size_t len, char16_t *utf16_output);

static void BM_ConvertUtf32ToUtf16_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, U'A');
    std::vector<char16_t> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf16(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToUtf16_BMP(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, 0x00004E2D); // 中
    std::vector<char16_t> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf16(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToUtf16_Supplementary(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, 0x0001F600); // 😀
    std::vector<char16_t> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf16(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

BENCHMARK(BM_ConvertUtf32ToUtf16_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToUtf16_BMP)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToUtf16_Supplementary)->Range(16, 1 << 20);

