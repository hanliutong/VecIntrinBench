#include <benchmark/benchmark.h>
#include <string>

size_t simdutf_utf8_length_from_utf16le(const char16_t *buf, size_t len);

static void BM_simdutf_utf8_length_from_utf16le(benchmark::State &state) {
  size_t len = state.range(0);
  std::u16string buf(len, u'a');
  for (auto _ : state) {
    size_t result = simdutf_utf8_length_from_utf16le(buf.c_str(), len);
    benchmark::DoNotOptimize(result);
  }
  state.SetBytesProcessed(state.iterations() * len * sizeof(char16_t));
}
BENCHMARK(BM_simdutf_utf8_length_from_utf16le)->Range(64, 4096);
