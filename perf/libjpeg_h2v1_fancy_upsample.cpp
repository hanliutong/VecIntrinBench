#include "perf_test.h"
#include "cmath"
extern void h2v1_fancy_upsample(int max_v_samp_factor, unsigned int downsampled_width,
                                unsigned char **input_data, unsigned char ***output_data);

static void BM_H2V1_Fancy_Upsample(benchmark::State& state) {
    const int downsampled_width = state.range(0) / 2;    const int output_width = state.range(0);
    const int height = 2;
    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            input_data[row][col] = (unsigned char)(row * 64 + col * 16);
        }
    }
    
    std::vector<unsigned char*> output_data(height);
    for (int row = 0; row < height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v1_fancy_upsample(height, downsampled_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
}

static void BM_H2V1_Fancy_UpsamplePatterns(benchmark::State& state) {
    const int downsampled_width = state.range(0) / 2;
    const int output_width = state.range(0);
    const int pattern = state.range(1);
    const int height = 2;

    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            unsigned char value;
            switch (pattern) {
            case 0:                value = 128;
                break;
            case 1:                value = (col % 2) ? 255 : 0;
                break;
            case 2:                value = (unsigned char)((col * 255) / downsampled_width);
                break;
            case 3:                value = (unsigned char)(128 + 127 * sin(col * 3.14159 / 32));
                break;
            case 4:            default:
                value = (unsigned char)((row * 73 + col * 97) % 256);
                break;
            }
            input_data[row][col] = value;
        }
    }
    
    std::vector<unsigned char*> output_data(height);
    for (int row = 0; row < height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v1_fancy_upsample(height, downsampled_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
}

static void BM_H2V1_Fancy_UpsampleEdgeCases(benchmark::State& state) {
    const int downsampled_width = state.range(0) / 2;
    const int output_width = state.range(0);
    const int edge_type = state.range(1);
    const int height = 2;

    std::vector<unsigned char*> input_data(height);
    for (int row = 0; row < height; row++) {
        input_data[row] = new unsigned char[downsampled_width];
        for (int col = 0; col < downsampled_width; col++) {
            unsigned char value;
            switch (edge_type) {
            case 0:                value = (col < downsampled_width / 2) ? 0 : 255;
                break;
            case 1:                value = ((col / 16) % 2) ? 255 : 0;
                break;
            case 2:                value = (col < downsampled_width / 2) ? 
                    (unsigned char)((col * 510) / downsampled_width) :
                    (unsigned char)(255 - ((col - downsampled_width/2) * 510) / downsampled_width);
                break;
            default:
                value = 128;
                break;
            }
            input_data[row][col] = value;
        }
    }
    
    std::vector<unsigned char*> output_data(height);
    for (int row = 0; row < height; row++) {
        output_data[row] = new unsigned char[output_width];
    }
    
    for (auto _ : state) {
        auto output_ptr = output_data.data();
        h2v1_fancy_upsample(height, downsampled_width, input_data.data(), &output_ptr);
        benchmark::DoNotOptimize(output_data[0]);
    }
    
    for (int row = 0; row < height; row++) {
        delete[] input_data[row];
        delete[] output_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * height);
}

BENCHMARK(BM_H2V1_Fancy_Upsample)
    ->Name("h2v1_fancy_upsample")
    ->RangeMultiplier(2)
    ->Range(128, 2048)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V1_Fancy_UpsamplePatterns)
    ->Name("h2v1_fancy_upsample/Patterns")
    ->ArgsProduct({
        {256, 512, 1024},        {0, 1, 2, 3, 4}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V1_Fancy_UpsampleEdgeCases)
    ->Name("h2v1_fancy_upsample/EdgeCases")
    ->ArgsProduct({
        {256, 512, 1024},        {0, 1, 2}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);
