#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>
#include <cstring>

extern size_t simdutf_convert_latin1_to_utf32(const char *buf, size_t len, char32_t *utf32_output);

static void BM_ConvertLatin1ToUtf32_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input(size, 'A');
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf32(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertLatin1ToUtf32_HighBit(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<uint8_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = 0xC0 + (i % 64);
    }
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf32(reinterpret_cast<const char*>(input.data()), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertLatin1ToUtf32_Mixed(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<uint8_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = (i % 2 == 0) ? 0x41 : 0xE9;
    }
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf32(reinterpret_cast<const char*>(input.data()), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

BENCHMARK(BM_ConvertLatin1ToUtf32_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertLatin1ToUtf32_HighBit)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertLatin1ToUtf32_Mixed)->Range(16, 1 << 20);

