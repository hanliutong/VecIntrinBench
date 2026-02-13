#include "perf_test.h"
#include <cstring>
extern void h2v2_upsample(int max_v_samp_factor, unsigned int output_width,
                          unsigned char **input_data, unsigned char ***output_data);

static void BM_H2V2_Upsample(benchmark::State& state) {
    const int input_width = state.range(0) / 2;    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;    const int output_height = state.range(1);
    
    std::vector<unsigned char*> input_data(input_height);
    for (int row = 0; row < input_height; row++) {
        input_data[row] = new unsigned char[input_width];
        for (int col = 0; col < input_width; col++) {
            input_data[row][col] = (unsigned char)(row * 32 + col * 8);
        }
    }
    
    std::vector<unsigned char*> output_data(output_height);
    for (int row = 0; row < output_height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v2_upsample(output_height, output_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_UpsamplePatterns(benchmark::State& state) {
    const int input_width = state.range(0) / 2;
    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;
    const int output_height = state.range(1);
    const int pattern = state.range(2);
    
    std::vector<unsigned char*> input_data(input_height);
    for (int row = 0; row < input_height; row++) {
        input_data[row] = new unsigned char[input_width];
        for (int col = 0; col < input_width; col++) {
            unsigned char value;
            switch (pattern) {
            case 0:                value = 128;
                break;
            case 1:                value = ((row + col) % 2) ? 255 : 0;
                break;
            case 2:                value = (unsigned char)((row * 255) / input_height);
                break;
            case 3:                value = (unsigned char)((col * 255) / input_width);
                break;
            case 4:            default:
                value = (unsigned char)((row * 59 + col * 113) % 256);
                break;
            }
            input_data[row][col] = value;
        }
    }
    
    std::vector<unsigned char*> output_data(output_height);
    for (int row = 0; row < output_height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v2_upsample(output_height, output_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_UpsampleLarge(benchmark::State& state) {
    const int size = state.range(0);    const int input_width = size / 2;
    const int output_width = size;
    const int input_height = size / 2;
    const int output_height = size;
    
    std::vector<unsigned char*> input_data(input_height);
    for (int row = 0; row < input_height; row++) {
        input_data[row] = new unsigned char[input_width];
        memset(input_data[row], (unsigned char)(row % 256), input_width);
    }
    
    std::vector<unsigned char*> output_data(output_height);
    for (int row = 0; row < output_height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v2_upsample(output_height, output_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

BENCHMARK(BM_H2V2_Upsample)
    ->Name("h2v2_upsample")
    ->ArgsProduct({
        {128, 256, 512, 1024, 2048},        {128, 256, 512, 1024}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_UpsamplePatterns)
    ->Name("h2v2_upsample/Patterns")
    ->ArgsProduct({
        {256, 512},        {256, 512},        {0, 1, 2, 3, 4}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_UpsampleLarge)
    ->Name("h2v2_upsample/Large")
    ->Arg(256)
    ->Arg(512)
    ->Arg(1024)
    ->Arg(2048)
    ->Unit(benchmark::kMillisecond)
    ->Iterations(10)
    ->Repetitions(3);
