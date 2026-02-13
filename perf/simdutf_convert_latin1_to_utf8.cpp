#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>
#include <cstring>

extern size_t simdutf_convert_latin1_to_utf8(const char *buf, size_t len, char *utf8_output);

static void BM_ConvertLatin1ToUtf8_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input(size, 'A');
    std::vector<char> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf8(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertLatin1ToUtf8_HighBit(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<uint8_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = 0xC0 + (i % 64);
    }
    std::vector<char> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf8(reinterpret_cast<const char*>(input.data()), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertLatin1ToUtf8_Mixed(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<uint8_t> input(size);
    for (size_t i = 0; i < size; i++) {
        input[i] = (i % 2 == 0) ? 0x41 : 0xC0;
    }
    std::vector<char> output(size * 2);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_latin1_to_utf8(reinterpret_cast<const char*>(input.data()), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

BENCHMARK(BM_ConvertLatin1ToUtf8_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertLatin1ToUtf8_HighBit)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertLatin1ToUtf8_Mixed)->Range(16, 1 << 20);

