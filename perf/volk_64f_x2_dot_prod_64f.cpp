#include <benchmark/benchmark.h>
#include <vector>

extern void volk_64f_x2_dot_prod_64f(double* result, const double* input, const double* taps, unsigned int num_points);

static void BM_volk_64f_x2_dot_prod_64f_N64(benchmark::State& state) {
    std::vector<double> a(64), b(64);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 64);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N64);

static void BM_volk_64f_x2_dot_prod_64f_N128(benchmark::State& state) {
    std::vector<double> a(128), b(128);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 128);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N128);

static void BM_volk_64f_x2_dot_prod_64f_N256(benchmark::State& state) {
    std::vector<double> a(256), b(256);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 256);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N256);

static void BM_volk_64f_x2_dot_prod_64f_N512(benchmark::State& state) {
    std::vector<double> a(512), b(512);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 512);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N512);

static void BM_volk_64f_x2_dot_prod_64f_N1024(benchmark::State& state) {
    std::vector<double> a(1024), b(1024);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 1024);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N1024);

static void BM_volk_64f_x2_dot_prod_64f_N2048(benchmark::State& state) {
    std::vector<double> a(2048), b(2048);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 2048);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N2048);

static void BM_volk_64f_x2_dot_prod_64f_N4096(benchmark::State& state) {
    std::vector<double> a(4096), b(4096);
    double result;
    for (auto _ : state) {
        volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 4096);
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_volk_64f_x2_dot_prod_64f_N4096);
