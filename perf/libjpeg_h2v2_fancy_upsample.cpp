#include "perf_test.h"

extern void h2v2_fancy_upsample(int max_v_samp_factor, unsigned int downsampled_width,
                                unsigned char **input_data, unsigned char ***output_data);

static void BM_H2V2_Fancy_Upsample(benchmark::State& state) {
    const int downsampled_width = state.range(0) / 2;    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;    const int output_height = state.range(1);
    const int context_rows = 2;    
    std::vector<unsigned char*> input_data(input_height + context_rows);
    for (int row = 0; row < input_height + context_rows; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            input_data[row][col] = (unsigned char)(row * 32 + col * 8);
        }
    }
    
    std::vector<unsigned char*> output_data(output_height);
    for (int row = 0; row < output_height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v2_fancy_upsample(output_height, downsampled_width, 
                           input_data.data() + 1, &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height + context_rows; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_Fancy_UpsamplePatterns(benchmark::State& state) {
    const int downsampled_width = state.range(0) / 2;
    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;
    const int output_height = state.range(1);
    const int pattern = state.range(2);
    const int context_rows = 2;
    
    std::vector<unsigned char*> input_data(input_height + context_rows);
    for (int row = 0; row < input_height + context_rows; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            unsigned char value;
            switch (pattern) {
            case 0:                value = 128;
                break;
            case 1:                value = ((row + col) % 2) ? 255 : 0;
                break;
            case 2:                value = (unsigned char)((row * 255) / (input_height + context_rows));
                break;
            case 3:                value = (unsigned char)((col * 255) / downsampled_width);
                break;
            case 4:                value = (unsigned char)(((row + col) * 255) / (input_height + downsampled_width));
                break;
            case 5:            default:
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
        h2v2_fancy_upsample(output_height, downsampled_width, 
                           input_data.data() + 1, &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height + context_rows; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_Fancy_UpsampleLarge(benchmark::State& state) {
    const int size = state.range(0);    const int downsampled_width = size / 2;
    const int output_width = size;
    const int input_height = size / 2;
    const int output_height = size;
    const int context_rows = 2;
    
    std::vector<unsigned char*> input_data(input_height + context_rows);
    for (int row = 0; row < input_height + context_rows; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            input_data[row][col] = (unsigned char)((row * 255) / (input_height + context_rows) * 0.7 + 
                                                   (col * 255) / downsampled_width * 0.3);
        }
    }
    
    std::vector<unsigned char*> output_data(output_height);
    for (int row = 0; row < output_height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v2_fancy_upsample(output_height, downsampled_width, 
                           input_data.data() + 1, &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < input_height + context_rows; row++) {
        delete[] input_data[row];
    }
    for (int row = 0; row < output_height; row++) {
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

BENCHMARK(BM_H2V2_Fancy_Upsample)
    ->Name("h2v2_fancy_upsample")
    ->ArgsProduct({
        {128, 256, 512, 1024, 2048},        {128, 256, 512, 1024}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_Fancy_UpsamplePatterns)
    ->Name("h2v2_fancy_upsample/Patterns")
    ->ArgsProduct({
        {256, 512},        {256, 512},        {0, 1, 2, 3, 4, 5}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_Fancy_UpsampleLarge)
    ->Name("h2v2_fancy_upsample/Large")
    ->Arg(256)
    ->Arg(512)
    ->Arg(1024)
    ->Arg(2048)
    ->Unit(benchmark::kMillisecond)
    ->Iterations(10)
    ->Repetitions(3);
