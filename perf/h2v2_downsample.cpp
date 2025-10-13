#include "perf_test.h"
#include <cstring>
extern void h2v2_downsample(unsigned int image_width, int max_v_samp_factor,
                            unsigned int v_samp_factor, unsigned int width_in_blocks,
                            unsigned char **input_data, unsigned char **output_data);

static void BM_H2V2_Downsample(benchmark::State& state) {
    const int width = state.range(0);
    const int height = state.range(1) * 2;    const int blocks_width = width / 16;
    
    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[width + 16];        for (int col = 0; col < width; col++) {
            input_data[row][col] = (unsigned char)(row * 32 + col * 4);
        }
    }
    
    int out_height = height / 2;
    int out_width = width / 2;
    std::vector<unsigned char*> output_data(out_height);
    for (int row = 0; row < out_height; row++) {
        output_data[row] = new unsigned char[out_width];
    }
    
    for (auto _ : state) {
        h2v2_downsample(width, height, out_height, blocks_width, input_data.data(), output_data.data());
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < out_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * out_width * out_height);
}

static void BM_H2V2_DownsamplePatterns(benchmark::State& state) {
    const int width = state.range(0);
    const int height_factor = state.range(1);
    const int pattern = state.range(2);
    const int height = height_factor * 2;    const int blocks_width = width / 16;
    
    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[width + 16];
        for (int col = 0; col < width; col++) {
            unsigned char value;
            switch (pattern) {
            case 0:                value = 128;
                break;
            case 1:                value = ((row + col) % 2) ? 255 : 0;
                break;
            case 2:                value = (unsigned char)((row * 255) / height);
                break;
            case 3:                value = (unsigned char)(((row + col) * 255) / (height + width));
                break;
            case 4:            default:
                value = (unsigned char)((row * 59 + col * 113) % 256);
                break;
            }
            input_data[row][col] = value;
        }
    }
    
    int out_height = height / 2;
    int out_width = width / 2;
    std::vector<unsigned char*> output_data(out_height);
    for (int row = 0; row < out_height; row++) {
        output_data[row] = new unsigned char[out_width];
    }
    
    for (auto _ : state) {
        h2v2_downsample(width, height, out_height, blocks_width, input_data.data(), output_data.data());
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < out_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * out_width * out_height);
}

static void BM_H2V2_DownsampleLarge(benchmark::State& state) {
    const int width = state.range(0);
    const int height = state.range(0);    const int blocks_width = width / 16;
    
    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[width + 16];
        memset(input_data[row], (unsigned char)(row % 256), width);
    }
    
    int out_height = height / 2;
    int out_width = width / 2;
    std::vector<unsigned char*> output_data(out_height);
    for (int row = 0; row < out_height; row++) {
        output_data[row] = new unsigned char[out_width];
    }
    
    for (auto _ : state) {
        h2v2_downsample(width, height, out_height, blocks_width, input_data.data(), output_data.data());
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < out_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * out_width * out_height);
}

BENCHMARK(BM_H2V2_Downsample)
    ->Name("h2v2_downsample")
    ->ArgsProduct({
        {64, 128, 256, 512, 1024},        {32, 64, 128, 256}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_DownsamplePatterns)
    ->Name("h2v2_downsample/Patterns")
    ->ArgsProduct({
        {128, 512},        {64, 256},        {0, 1, 2, 3, 4}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_DownsampleLarge)
    ->Name("h2v2_downsample/Large")
    ->Arg(256)
    ->Arg(512)
    ->Arg(1024)
    ->Arg(2048)
    ->Unit(benchmark::kMillisecond)
    ->Iterations(10)
    ->Repetitions(3);
