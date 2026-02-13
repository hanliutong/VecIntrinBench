#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>
#include <string>

extern size_t simdutf_convert_utf8_to_utf32(const char *buf, size_t len, char32_t *utf32_output);

static void BM_ConvertUtf8ToUtf32_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::string input(size, 'A');
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_utf32(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertUtf8ToUtf32_TwoByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input;
    for (size_t i = 0; i < size; i++) {
        input.push_back((char)0xC3);
        input.push_back((char)0xA9);
    }
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_utf32(input.data(), input.size(), output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * input.size());
}

static void BM_ConvertUtf8ToUtf32_ThreeByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input;
    for (size_t i = 0; i < size; i++) {
        input.push_back((char)0xE4);
        input.push_back((char)0xB8);
        input.push_back((char)0xAD);
    }
    std::vector<char32_t> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_utf32(input.data(), input.size(), output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * input.size());
}

BENCHMARK(BM_ConvertUtf8ToUtf32_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf8ToUtf32_TwoByte)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf8ToUtf32_ThreeByte)->Range(16, 1 << 20);

