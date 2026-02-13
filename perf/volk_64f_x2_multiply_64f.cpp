#include <benchmark/benchmark.h>
#include <vector>

extern void volk_64f_x2_multiply_64f(double* cVector, const double* aVector, const double* bVector, unsigned int num_points);

static void BM_volk_64f_x2_multiply_64f_N64(benchmark::State& state) {
    std::vector<double> a(64), b(64), c(64);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 64);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N64);

static void BM_volk_64f_x2_multiply_64f_N128(benchmark::State& state) {
    std::vector<double> a(128), b(128), c(128);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 128);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N128);

static void BM_volk_64f_x2_multiply_64f_N256(benchmark::State& state) {
    std::vector<double> a(256), b(256), c(256);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 256);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N256);

static void BM_volk_64f_x2_multiply_64f_N512(benchmark::State& state) {
    std::vector<double> a(512), b(512), c(512);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 512);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N512);

static void BM_volk_64f_x2_multiply_64f_N1024(benchmark::State& state) {
    std::vector<double> a(1024), b(1024), c(1024);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 1024);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N1024);

static void BM_volk_64f_x2_multiply_64f_N2048(benchmark::State& state) {
    std::vector<double> a(2048), b(2048), c(2048);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 2048);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N2048);

static void BM_volk_64f_x2_multiply_64f_N4096(benchmark::State& state) {
    std::vector<double> a(4096), b(4096), c(4096);
    for (auto _ : state) {
        volk_64f_x2_multiply_64f(c.data(), a.data(), b.data(), 4096);
        benchmark::DoNotOptimize(c.data());
    }
}
BENCHMARK(BM_volk_64f_x2_multiply_64f_N4096);
