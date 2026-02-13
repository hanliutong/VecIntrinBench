#include "perf_test.h"

extern void quantsmooth_predict(const unsigned char* image, const unsigned char* image2,
                                  int stride, float* fbuf, int n);

static void BM_QuantsmoothPredict(benchmark::State& state) {
    const int n = 8;
    const int size = n * n;
    const int stride = n + 2;
    const int image_size = (n + 2) * stride;
    
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    
    for (int i = 0; i < image_size; i++) {
        image[i] = (i * 13) % 256;
        image2[i] = (i * 17) % 256;
    }
    
    for (auto _ : state) {
        quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, 
                            stride, fbuf.data(), n);
        benchmark::DoNotOptimize(fbuf.data());
        benchmark::ClobberMemory();
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * size * sizeof(float));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * size);
}

static void BM_QuantsmoothPredictPatterns(benchmark::State& state) {
    const int n = 8;
    const int size = n * n;
    const int stride = n + 2;
    const int image_size = (n + 2) * stride;
    const int pattern = state.range(0);
    
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    
    for (int y = 0; y < n + 2; y++) {
        for (int x = 0; x < stride; x++) {
            int idx = y * stride + x;
            unsigned char value1, value2;
            switch (pattern) {
            case 0:
                value1 = 128;
                value2 = 128;
                break;
            case 1:
                value1 = (x + y) % 256;
                value2 = (x + y) % 256;
                break;
            case 2:
                value1 = ((x + y) % 2) ? 0 : 255;
                value2 = ((x + y) % 2) ? 255 : 0;
                break;
            case 3:
            default:
                value1 = (y * 25) % 256;
                value2 = (x * 25) % 256;
                break;
            }
            image[idx] = value1;
            image2[idx] = value2;
        }
    }
    
    for (auto _ : state) {
        quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1,
                            stride, fbuf.data(), n);
        benchmark::DoNotOptimize(fbuf.data());
        benchmark::ClobberMemory();
    }
    
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * size * sizeof(float));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * size);
}

BENCHMARK(BM_QuantsmoothPredict)
    ->Name("quantsmooth_predict")
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);

BENCHMARK(BM_QuantsmoothPredictPatterns)
    ->Name("quantsmooth_predict/Patterns")
    ->Arg(0)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Unit(benchmark::kMicrosecond)
    ->Iterations(1000)
    ->Repetitions(3);
