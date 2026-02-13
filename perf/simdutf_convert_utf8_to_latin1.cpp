#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>
#include <string>

extern size_t simdutf_convert_utf8_to_latin1(const char *buf, size_t len, char *latin1_output);

static void BM_ConvertUtf8ToLatin1_ASCII(benchmark::State &state) {
    const size_t size = state.range(0);
    std::string input(size, 'A');
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_latin1(input.data(), size, output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * size);
}

static void BM_ConvertUtf8ToLatin1_TwoByte(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input;
    for (size_t i = 0; i < size; i++) {
        input.push_back((char)0xC3);
        input.push_back((char)0xA9);
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_latin1(input.data(), input.size(), output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * input.size());
}

static void BM_ConvertUtf8ToLatin1_Mixed(benchmark::State &state) {
    const size_t size = state.range(0);
    std::vector<char> input;
    for (size_t i = 0; i < size; i++) {
        if (i % 2 == 0) {
            input.push_back('A');
        } else {
            input.push_back((char)0xC3);
            input.push_back((char)0xA9);
        }
    }
    std::vector<char> output(size);
    for (auto _ : state) {
        benchmark::DoNotOptimize(
            simdutf_convert_utf8_to_latin1(input.data(), input.size(), output.data())
        );
    }
    state.SetBytesProcessed(state.iterations() * input.size());
}

BENCHMARK(BM_ConvertUtf8ToLatin1_ASCII)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf8ToLatin1_TwoByte)->Range(16, 1 << 20);
BENCHMARK(BM_ConvertUtf8ToLatin1_Mixed)->Range(16, 1 << 20);

