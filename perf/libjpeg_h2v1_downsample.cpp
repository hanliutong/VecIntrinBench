#include "perf_test.h"

extern void h2v1_downsample(unsigned int image_width, int max_v_samp_factor,
                            unsigned int v_samp_factor, unsigned int width_in_blocks,
                            unsigned char **input_data, unsigned char **output_data);

static void BM_H2V1_Downsample(benchmark::State& state) {
    const int width = state.range(0);
    const int height = 2;    const int blocks_width = width / 16;

    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[width + 16];        for (int col = 0; col < width; col++) {
            input_data[row][col] = (unsigned char)(row * 64 + col * 8);
        }
    }
    
    int out_width = width / 2;
    std::vector<unsigned char*> output_data(1);
    output_data[0] = new unsigned char[out_width];
    
    for (auto _ : state) {
        h2v1_downsample(width, height, 1, blocks_width, input_data.data(), output_data.data());
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
    }
    delete[] output_data[0];
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * out_width);
}

static void BM_H2V1_DownsamplePatterns(benchmark::State& state) {
    const int width = state.range(0);
    const int pattern = state.range(1);
    const int height = 2;
    const int blocks_width = width / 16;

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
            case 2:                value = (unsigned char)((col * 255) / width);
                break;
            case 3:            default:
                value = (unsigned char)((row * 73 + col * 97) % 256);
                break;
            }
            input_data[row][col] = value;
        }
    }
    
    int out_width = width / 2;
    std::vector<unsigned char*> output_data(1);
    output_data[0] = new unsigned char[out_width];
    
    for (auto _ : state) {
        h2v1_downsample(width, height, 1, blocks_width, input_data.data(), output_data.data());
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
    }
    delete[] output_data[0];
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * out_width);
}

BENCHMARK(BM_H2V1_Downsample)
    ->Name("h2v1_downsample")
    ->RangeMultiplier(2)
    ->Range(64, 1024)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V1_DownsamplePatterns)
    ->Name("h2v1_downsample/Patterns")
    ->ArgsProduct({
        {64, 256, 1024},        {0, 1, 2, 3}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
