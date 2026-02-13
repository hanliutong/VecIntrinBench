#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern size_t simdutf_convert_utf32_to_utf8(const char32_t *buf, size_t len, char *utf8_output);

static void BM_ConvertUtf32ToUtf8_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, U'A');
    std::vector<char> output(size * 4);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf8(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToUtf8_TwoByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, 0x00E9); // é
    std::vector<char> output(size * 4);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf8(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToUtf8_ThreeByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, 0x4E2D); // 中
    std::vector<char> output(size * 4);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf8(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_ConvertUtf32ToUtf8_FourByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char32_t> input(size, 0x1F600); // 😀
    std::vector<char> output(size * 4);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf32_to_utf8(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

BENCHMARK(BM_ConvertUtf32ToUtf8_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToUtf8_TwoByte)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToUtf8_ThreeByte)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf32ToUtf8_FourByte)->Range(16, 1 << 20);

