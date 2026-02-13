#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstring>

#define QK8_0 32

typedef uint16_t ggml_half;

inline float ggml_fp16_to_fp32(ggml_half h) {
    uint32_t tmp = ((uint32_t)h) << 16;
    float f;
    memcpy(&f, &tmp, sizeof(f));
    return f;
}

inline ggml_half ggml_fp32_to_fp16(float f) {
    uint32_t tmp;
    memcpy(&tmp, &f, sizeof(f));
    return (ggml_half)(tmp >> 16);
}

typedef struct {
    ggml_half d;
    int8_t qs[QK8_0];
} block_q8_0;

void quantize_row_q8_0(const float * __restrict x, void * __restrict vy, int64_t k);

// 辅助函数：反量化Q8_0
void dequantize_q8_0(const block_q8_0* blocks, float* output, int n) {
    const int nb = n / QK8_0;
    for (int i = 0; i < nb; i++) {
        const float d = ggml_fp16_to_fp32(blocks[i].d);
        for (int j = 0; j < QK8_0; j++) {
            output[i * QK8_0 + j] = blocks[i].qs[j] * d;
        }
    }
}

TEST(LlamaQuantizeQ8_0Test, BasicQuantization) {
    const int n = 256;  // 8 blocks
    std::vector<float> input(n);
    std::vector<block_q8_0> quantized(n / QK8_0);
    std::vector<float> dequantized(n);

    // 初始化随机数种子
    srand(time(NULL));

    // 生成随机输入数据
    for (int i = 0; i < n; i++) {
        input[i] = ((float)rand() / RAND_MAX) * 20.0f - 10.0f; // [-10, 10]
    }

    // 量化
    quantize_row_q8_0(input.data(), quantized.data(), n);

    // 反量化
    dequantize_q8_0(quantized.data(), dequantized.data(), n);

    // 验证：量化误差应该较小
    // Q8_0使用int8量化，理论最大误差约为 max_val / 127
    for (int i = 0; i < n; i++) {
        float error = std::abs(input[i] - dequantized[i]);
        // 允许的误差：对于[-10, 10]的范围，误差应该 < 0.2
        EXPECT_LT(error, 0.2f) << "Index: " << i 
                                << ", Input: " << input[i] 
                                << ", Dequantized: " << dequantized[i];
    }
}

TEST(LlamaQuantizeQ8_0Test, ZeroInput) {
    const int n = 128;
    std::vector<float> input(n, 0.0f);
    std::vector<block_q8_0> quantized(n / QK8_0);
    std::vector<float> dequantized(n);

    quantize_row_q8_0(input.data(), quantized.data(), n);
    dequantize_q8_0(quantized.data(), dequantized.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_FLOAT_EQ(dequantized[i], 0.0f);
    }
}

TEST(LlamaQuantizeQ8_0Test, UniformInput) {
    const int n = 64;
    const float value = 5.0f;
    std::vector<float> input(n, value);
    std::vector<block_q8_0> quantized(n / QK8_0);
    std::vector<float> dequantized(n);

    quantize_row_q8_0(input.data(), quantized.data(), n);
    dequantize_q8_0(quantized.data(), dequantized.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(dequantized[i], value, 0.1f);
    }
}

TEST(LlamaQuantizeQ8_0Test, LargeInput) {
    const int n = 1024;  // 32 blocks
    std::vector<float> input(n);
    std::vector<block_q8_0> quantized(n / QK8_0);
    std::vector<float> dequantized(n);

    for (int i = 0; i < n; i++) {
        input[i] = sin(i * 0.1f) * 50.0f;  // 正弦波，范围[-50, 50]
    }

    quantize_row_q8_0(input.data(), quantized.data(), n);
    dequantize_q8_0(quantized.data(), dequantized.data(), n);

    // 验证量化精度
    float max_error = 0.0f;
    for (int i = 0; i < n; i++) {
        float error = std::abs(input[i] - dequantized[i]);
        max_error = std::max(max_error, error);
    }
    
    // 对于[-50, 50]的范围，最大误差应该 < 0.5
    EXPECT_LT(max_error, 0.5f);
}
