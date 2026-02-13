#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>
#include <cstring>

extern size_t simdutf_utf8_length_from_latin1(const char *buf, size_t len);

static void BM_Utf8LengthFromLatin1_PureASCII(benchmark::State &state) {
  size_t size = state.range(0);
  std::vector<char> input(size, 'A');
  
  for (auto _ : state) {
    size_t result = simdutf_utf8_length_from_latin1(input.data(), size);
    benchmark::DoNotOptimize(result);
  }
  state.SetBytesProcessed(state.iterations() * size);
}

static void BM_Utf8LengthFromLatin1_PureHighBit(benchmark::State &state) {
  size_t size = state.range(0);
  std::vector<uint8_t> input(size);
  for (size_t i = 0; i < size; i++) {
    input[i] = 0x80 + (i % 128);
  }
  
  for (auto _ : state) {
    size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), size);
    benchmark::DoNotOptimize(result);
  }
  state.SetBytesProcessed(state.iterations() * size);
}

static void BM_Utf8LengthFromLatin1_Mixed(benchmark::State &state) {
  size_t size = state.range(0);
  std::vector<uint8_t> input(size);
  for (size_t i = 0; i < size; i++) {
    input[i] = (i % 2 == 0) ? (0x40 + (i % 64)) : (0x80 + (i % 128));
  }
  
  for (auto _ : state) {
    size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), size);
    benchmark::DoNotOptimize(result);
  }
  state.SetBytesProcessed(state.iterations() * size);
}

static void BM_Utf8LengthFromLatin1_Random(benchmark::State &state) {
  size_t size = state.range(0);
  std::vector<uint8_t> input(size);
  for (size_t i = 0; i < size; i++) {
    input[i] = i & 0xFF;
  }
  
  for (auto _ : state) {
    size_t result = simdutf_utf8_length_from_latin1(reinterpret_cast<const char*>(input.data()), size);
    benchmark::DoNotOptimize(result);
  }
  state.SetBytesProcessed(state.iterations() * size);
}

BENCHMARK(BM_Utf8LengthFromLatin1_PureASCII)->Range(16, 1<<20);
BENCHMARK(BM_Utf8LengthFromLatin1_PureHighBit)->Range(16, 1<<20);
BENCHMARK(BM_Utf8LengthFromLatin1_Mixed)->Range(16, 1<<20);
BENCHMARK(BM_Utf8LengthFromLatin1_Random)->Range(16, 1<<20);
