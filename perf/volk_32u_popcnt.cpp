#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern void volk_32u_popcnt(uint32_t* ret, const uint32_t value);

static void BM_volk_32u_popcnt(benchmark::State& state) {
    uint32_t value = 0x5A5A5A5A;
    uint32_t result;
    for (auto _ : state) {
        volk_32u_popcnt(&result, value);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_32u_popcnt);
