#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern void volk_64u_byteswap(uint64_t* intsToSwap, unsigned int num_points);

static void BM_volk_64u_byteswap_N64(benchmark::State& state) {
    std::vector<uint64_t> data(64);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 64);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N64);

static void BM_volk_64u_byteswap_N128(benchmark::State& state) {
    std::vector<uint64_t> data(128);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 128);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N128);

static void BM_volk_64u_byteswap_N256(benchmark::State& state) {
    std::vector<uint64_t> data(256);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 256);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N256);

static void BM_volk_64u_byteswap_N512(benchmark::State& state) {
    std::vector<uint64_t> data(512);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 512);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N512);

static void BM_volk_64u_byteswap_N1024(benchmark::State& state) {
    std::vector<uint64_t> data(1024);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 1024);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N1024);

static void BM_volk_64u_byteswap_N2048(benchmark::State& state) {
    std::vector<uint64_t> data(2048);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 2048);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N2048);

static void BM_volk_64u_byteswap_N4096(benchmark::State& state) {
    std::vector<uint64_t> data(4096);
    for (auto _ : state) {
        volk_64u_byteswap(data.data(), 4096);
        benchmark::DoNotOptimize(data.data());
    }
}
BENCHMARK(BM_volk_64u_byteswap_N4096);
