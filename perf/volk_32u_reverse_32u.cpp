#include <benchmark/benchmark.h>
#include <vector>
#include <cstdint>

extern void volk_32u_reverse_32u(uint32_t* out, const uint32_t* in, unsigned int num_points);

static void BM_volk_32u_reverse_32u_N64(benchmark::State& state) {
    std::vector<uint32_t> in(64), out(64);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 64);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N64);

static void BM_volk_32u_reverse_32u_N128(benchmark::State& state) {
    std::vector<uint32_t> in(128), out(128);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 128);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N128);

static void BM_volk_32u_reverse_32u_N256(benchmark::State& state) {
    std::vector<uint32_t> in(256), out(256);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 256);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N256);

static void BM_volk_32u_reverse_32u_N512(benchmark::State& state) {
    std::vector<uint32_t> in(512), out(512);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 512);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N512);

static void BM_volk_32u_reverse_32u_N1024(benchmark::State& state) {
    std::vector<uint32_t> in(1024), out(1024);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 1024);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N1024);

static void BM_volk_32u_reverse_32u_N2048(benchmark::State& state) {
    std::vector<uint32_t> in(2048), out(2048);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 2048);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N2048);

static void BM_volk_32u_reverse_32u_N4096(benchmark::State& state) {
    std::vector<uint32_t> in(4096), out(4096);
    for (auto _ : state) {
        volk_32u_reverse_32u(out.data(), in.data(), 4096);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_32u_reverse_32u_N4096);
