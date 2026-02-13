#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstring>

#define QK8_1 32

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
    ggml_half s;
    int8_t qs[QK8_1];
} block_q8_1;

void quantize_row_q8_1(const float * __restrict x, void * __restrict vy, int64_t k);

void quantize_row_q8_1_reference(const float * __restrict x, block_q8_1 * __restrict y, int64_t k) {
    const int nb = k / QK8_1;
    
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK8_1; j++) {
            const float v = x[i*QK8_1 + j];
            if (fabsf(v) > amax) amax = fabsf(v);
        }
        
        const float d = amax / 127.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        y[i].d = ggml_fp32_to_fp16(d);
        
        int sum = 0;
        for (int j = 0; j < QK8_1; j++) {
            int q = (int)roundf(x[i*QK8_1 + j] * id);
            y[i].qs[j] = q;
            sum += q;
        }
        
        y[i].s = ggml_fp32_to_fp16(d * sum);
    }
}

TEST(LlamaQuantizeQ8_1Test, ZeroInput) {
    const int n = 128;
    std::vector<float> input(n, 0.0f);
    std::vector<block_q8_1> quantized(n / QK8_1);
    
    quantize_row_q8_1(input.data(), quantized.data(), n);
    
    for (size_t i = 0; i < quantized.size(); i++) {
        EXPECT_FLOAT_EQ(ggml_fp16_to_fp32(quantized[i].d), 0.0f);
        EXPECT_FLOAT_EQ(ggml_fp16_to_fp32(quantized[i].s), 0.0f);
        for (int j = 0; j < QK8_1; j++) {
            EXPECT_EQ(quantized[i].qs[j], 0);
        }
    }
}

TEST(LlamaQuantizeQ8_1Test, UniformInput) {
    const int n = 64;
    const float value = 5.0f;
    std::vector<float> input(n, value);
    std::vector<block_q8_1> quantized(n / QK8_1);
    
    quantize_row_q8_1(input.data(), quantized.data(), n);
    
    for (size_t i = 0; i < quantized.size(); i++) {
        float d = ggml_fp16_to_fp32(quantized[i].d);
        EXPECT_NEAR(d, value / 127.0f, 0.01f);
        
        for (int j = 0; j < QK8_1; j++) {
            EXPECT_NEAR(quantized[i].qs[j], 127, 1);
        }
        
        float expected_s = d * QK8_1 * 127.0f;
        float actual_s = ggml_fp16_to_fp32(quantized[i].s);
        EXPECT_NEAR(actual_s, expected_s, expected_s * 0.01f);
    }
}

TEST(LlamaQuantizeQ8_1Test, RandomData) {
    const int n = 256;
    std::vector<float> input(n);
    std::vector<block_q8_1> quantized(n / QK8_1);
    std::vector<block_q8_1> reference(n / QK8_1);
    
    srand(42);
    for (int i = 0; i < n; i++) {
        input[i] = ((float)rand() / RAND_MAX) * 20.0f - 10.0f;
    }
    
    quantize_row_q8_1(input.data(), quantized.data(), n);
    quantize_row_q8_1_reference(input.data(), reference.data(), n);
    
    for (size_t i = 0; i < quantized.size(); i++) {
        float d_actual = ggml_fp16_to_fp32(quantized[i].d);
        float d_ref = ggml_fp16_to_fp32(reference[i].d);
        EXPECT_NEAR(d_actual, d_ref, d_ref * 0.01f);
        
        float s_actual = ggml_fp16_to_fp32(quantized[i].s);
        float s_ref = ggml_fp16_to_fp32(reference[i].s);
        EXPECT_NEAR(s_actual, s_ref, std::abs(s_ref) * 0.01f + 0.1f);
        
        for (int j = 0; j < QK8_1; j++) {
            EXPECT_EQ(quantized[i].qs[j], reference[i].qs[j]);
        }
    }
}

TEST(LlamaQuantizeQ8_1Test, LargeInput) {
    const int n = 512;
    std::vector<float> input(n);
    std::vector<block_q8_1> quantized(n / QK8_1);
    
    for (int i = 0; i < n; i++) {
        input[i] = sin(i * 0.1f) * 50.0f;
    }
    
    quantize_row_q8_1(input.data(), quantized.data(), n);
    
    for (size_t i = 0; i < quantized.size(); i++) {
        float d = ggml_fp16_to_fp32(quantized[i].d);
        EXPECT_GT(d, 0.0f);
        
        int sum = 0;
        for (int j = 0; j < QK8_1; j++) {
            sum += quantized[i].qs[j];
        }
        
        float s_actual = ggml_fp16_to_fp32(quantized[i].s);
        float s_expected = d * sum;
        EXPECT_NEAR(s_actual, s_expected, std::abs(s_expected) * 0.01f + 0.1f);
    }
}
