#include <benchmark/benchmark.h>
#include <vector>

enum error_code {
  SUCCESS = 0,
  TOO_LARGE = 5,
  SURROGATE = 6,
};

struct result {
  error_code error;
  size_t count;
  
  result(error_code err, size_t pos) : error(err), count(pos) {}
};

result simdutf_validate_utf32_with_errors(const char32_t *src, size_t len);

static void BM_validate_utf32_with_errors_valid(benchmark::State& state) {
  const size_t size = state.range(0);
  std::vector<char32_t> input(size);
  
  for (size_t i = 0; i < size; i++) {
    input[i] = U'A' + (i % 26);
  }
  
  for (auto _ : state) {
    result res = simdutf_validate_utf32_with_errors(input.data(), size);
    benchmark::DoNotOptimize(res);
  }
  
  state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

static void BM_validate_utf32_with_errors_invalid(benchmark::State& state) {
  const size_t size = state.range(0);
  std::vector<char32_t> input(size);
  
  for (size_t i = 0; i < size; i++) {
    input[i] = U'A' + (i % 26);
  }
  input[size / 2] = 0xD800;  // Invalid surrogate in the middle
  
  for (auto _ : state) {
    result res = simdutf_validate_utf32_with_errors(input.data(), size);
    benchmark::DoNotOptimize(res);
  }
  
  state.SetBytesProcessed(state.iterations() * size * sizeof(char32_t));
}

BENCHMARK(BM_validate_utf32_with_errors_valid)->Range(64, 1<<20);
BENCHMARK(BM_validate_utf32_with_errors_invalid)->Range(64, 1<<20);
