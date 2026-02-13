#include "perf_test.h"
#include <benchmark/benchmark.h>
extern void volk_8u_x4_conv_k7_r2_8u(unsigned char* Y, unsigned char* X, unsigned char* syms, unsigned char* dec, unsigned int framebits, unsigned int excess, unsigned char* Branchtab);

static void BM_V8uX4ConvK7R28u(benchmark::State& state) {
    int framebits = state.range(0);
    int excess = 6;
    int numstates = 64;
    
    auto Y = sequence_vector<unsigned char>(numstates);
    auto X = sequence_vector<unsigned char>(numstates);
    auto syms = sequence_vector<unsigned char>((framebits + excess) * 2);
    auto dec = sequence_vector<unsigned char>((framebits + excess) * 8);
    auto Branchtab = sequence_vector<unsigned char>(numstates);
    
    for (auto _ : state) {
        volk_8u_x4_conv_k7_r2_8u(Y.data(), X.data(), syms.data(), dec.data(), framebits, excess, Branchtab.data());
        benchmark::DoNotOptimize(Y.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * framebits);
}

BENCHMARK(BM_V8uX4ConvK7R28u)->Args({64})->Args({128})->Args({256})->Args({512})->Args({1024});
