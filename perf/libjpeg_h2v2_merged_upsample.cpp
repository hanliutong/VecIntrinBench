#include "perf_test.h"
#include <cstring>
extern void h2v2_merged_upsample(unsigned int output_width, unsigned char ***input_buf,
                                 unsigned int input_row, unsigned char **output_buf);

static void BM_H2V2_MergedUpsample(benchmark::State& state) {
    const int input_width = state.range(0) / 2;    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;    const int output_height = state.range(1);
    
    std::vector<std::vector<unsigned char*>> ycc_planes(3);
    for (int plane = 0; plane < 3; plane++) {
        ycc_planes[plane].resize(input_height);
        for (int row = 0; row < input_height; row++) {
            ycc_planes[plane][row] = new unsigned char[input_width];
            for (int col = 0; col < input_width; col++) {
                if (plane == 0) {                    ycc_planes[plane][row][col] = (unsigned char)(row * 32 + col * 8);
                } else {                    ycc_planes[plane][row][col] = 128;                }
            }
        }
    }
    
    std::vector<unsigned char*> rgb_data(output_height);
    for (int row = 0; row < output_height; row++) {
        rgb_data[row] = new unsigned char[output_width * 3];    }
    
    unsigned char **ycc_input[3] = {
        ycc_planes[0].data(),        ycc_planes[1].data(),        ycc_planes[2].data()    };
    
    for (auto _ : state) {
        h2v2_merged_upsample(output_width, ycc_input, 0, rgb_data.data());
        benchmark::DoNotOptimize(rgb_data[0]);
    }
    
    for (int plane = 0; plane < 3; plane++) {
        for (int row = 0; row < input_height; row++) {
            delete[] ycc_planes[plane][row];
        }
    }
    for (int row = 0; row < output_height; row++) {
        delete[] rgb_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height * 3);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_MergedUpsamplePatterns(benchmark::State& state) {
    const int input_width = state.range(0) / 2;
    const int output_width = state.range(0);
    const int input_height = state.range(1) / 2;
    const int output_height = state.range(1);
    const int pattern = state.range(2);
    
    std::vector<std::vector<unsigned char*>> ycc_planes(3);
    for (int plane = 0; plane < 3; plane++) {
        ycc_planes[plane].resize(input_height);
        for (int row = 0; row < input_height; row++) {
            ycc_planes[plane][row] = new unsigned char[input_width];
            for (int col = 0; col < input_width; col++) {
                unsigned char value;
                if (plane == 0) {                    switch (pattern) {
                    case 0:                        value = 128;
                        break;
                    case 1:                        value = (unsigned char)(((row * 255) / input_height + (col * 255) / input_width) / 2);
                        break;
                    case 2:                        value = ((row + col) % 2) ? 255 : 0;
                        break;
                    case 3:                        value = (row < input_height/2) ? 
                            ((col < input_width/2) ? 64 : 128) :
                            ((col < input_width/2) ? 192 : 255);
                        break;
                    case 4:                    default:
                        value = (unsigned char)((row * 73 + col * 97) % 256);
                        break;
                    }
                } else {                    switch (pattern) {
                    case 0:                        value = 128;
                        break;
                    case 1:                        value = (plane == 1) ? 
                            (unsigned char)(32 + (col * 192) / input_width) :
                            (unsigned char)(224 - (row * 192) / input_height);
                        break;
                    case 2:                        value = ((row + col + plane) % 2) ? 255 : 0;
                        break;
                    case 3:                        value = (plane == 1) ?
                            ((row < input_height/2) ? 64 : 192) :
                            ((col < input_width/2) ? 64 : 192);
                        break;
                    case 4:                    default:
                        value = (unsigned char)((row * 59 + col * 113 + plane * 31) % 256);
                        break;
                    }
                }
                ycc_planes[plane][row][col] = value;
            }
        }
    }
    
    std::vector<unsigned char*> rgb_data(output_height);
    for (int row = 0; row < output_height; row++) {
        rgb_data[row] = new unsigned char[output_width * 3];
    }
    
    unsigned char **ycc_input[3] = {
        ycc_planes[0].data(),
        ycc_planes[1].data(),
        ycc_planes[2].data()
    };
    
    for (auto _ : state) {
        h2v2_merged_upsample(output_width, ycc_input, 0, rgb_data.data());
        benchmark::DoNotOptimize(rgb_data[0]);
    }
    
    for (int plane = 0; plane < 3; plane++) {
        for (int row = 0; row < input_height; row++) {
            delete[] ycc_planes[plane][row];
        }
    }
    for (int row = 0; row < output_height; row++) {
        delete[] rgb_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height * 3);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

static void BM_H2V2_MergedUpsampleLarge(benchmark::State& state) {
    const int size = state.range(0);    const int input_width = size / 2;
    const int output_width = size;
    const int input_height = size / 2;
    const int output_height = size;
    
    std::vector<std::vector<unsigned char*>> ycc_planes(3);
    for (int plane = 0; plane < 3; plane++) {
        ycc_planes[plane].resize(input_height);
        for (int row = 0; row < input_height; row++) {
            ycc_planes[plane][row] = new unsigned char[input_width];
            if (plane == 0) {                memset(ycc_planes[plane][row], (unsigned char)(128 + row % 64), input_width);
            } else {                memset(ycc_planes[plane][row], (unsigned char)(128 + (plane == 1 ? 16 : -16)), input_width);
            }
        }
    }
    
    std::vector<unsigned char*> rgb_data(output_height);
    for (int row = 0; row < output_height; row++) {
        rgb_data[row] = new unsigned char[output_width * 3];
    }
    
    unsigned char **ycc_input[3] = {
        ycc_planes[0].data(),
        ycc_planes[1].data(),
        ycc_planes[2].data()
    };
    
    for (auto _ : state) {
        h2v2_merged_upsample(output_width, ycc_input, 0, rgb_data.data());
        benchmark::DoNotOptimize(rgb_data[0]);
    }
    
    for (int plane = 0; plane < 3; plane++) {
        for (int row = 0; row < input_height; row++) {
            delete[] ycc_planes[plane][row];
        }
    }
    for (int row = 0; row < output_height; row++) {
        delete[] rgb_data[row];
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height * 3);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * output_width * output_height);
}

BENCHMARK(BM_H2V2_MergedUpsample)
    ->Name("h2v2_merged_upsample")
    ->ArgsProduct({
        {128, 256, 512, 1024, 2048},        {128, 256, 512, 1024}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_MergedUpsamplePatterns)
    ->Name("h2v2_merged_upsample/Patterns")
    ->ArgsProduct({
        {256, 512},        {256, 512},        {0, 1, 2, 3, 4}    })
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(100)
    ->Repetitions(3);

BENCHMARK(BM_H2V2_MergedUpsampleLarge)
    ->Name("h2v2_merged_upsample/Large")
    ->Arg(256)
    ->Arg(512)
    ->Arg(1024)
    ->Arg(2048)
    ->Unit(benchmark::kMillisecond)
    ->Iterations(10)
    ->Repetitions(3);
