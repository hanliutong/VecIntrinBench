#include <benchmark/benchmark.h>
#include <cstdint>

extern void volk_64u_popcnt(uint64_t* ret, const uint64_t value);

static void BM_volk_64u_popcnt(benchmark::State& state) {
    uint64_t value = 0x5A5A5A5A5A5A5A5AULL;
    uint64_t result;
    for (auto _ : state) {
        volk_64u_popcnt(&result, value);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64u_popcnt);
