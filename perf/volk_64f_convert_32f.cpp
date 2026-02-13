#include <benchmark/benchmark.h>
#include <vector>

extern void volk_64f_convert_32f(float* outputVector, const double* inputVector, unsigned int num_points);

static void BM_volk_64f_convert_32f_N64(benchmark::State& state) {
    std::vector<double> in(64);
    std::vector<float> out(64);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 64);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N64);

static void BM_volk_64f_convert_32f_N128(benchmark::State& state) {
    std::vector<double> in(128);
    std::vector<float> out(128);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 128);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N128);

static void BM_volk_64f_convert_32f_N256(benchmark::State& state) {
    std::vector<double> in(256);
    std::vector<float> out(256);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 256);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N256);

static void BM_volk_64f_convert_32f_N512(benchmark::State& state) {
    std::vector<double> in(512);
    std::vector<float> out(512);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 512);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N512);

static void BM_volk_64f_convert_32f_N1024(benchmark::State& state) {
    std::vector<double> in(1024);
    std::vector<float> out(1024);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 1024);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N1024);

static void BM_volk_64f_convert_32f_N2048(benchmark::State& state) {
    std::vector<double> in(2048);
    std::vector<float> out(2048);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 2048);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N2048);

static void BM_volk_64f_convert_32f_N4096(benchmark::State& state) {
    std::vector<double> in(4096);
    std::vector<float> out(4096);
    for (auto _ : state) {
        volk_64f_convert_32f(out.data(), in.data(), 4096);
        benchmark::DoNotOptimize(out.data());
    }
}
BENCHMARK(BM_volk_64f_convert_32f_N4096);
