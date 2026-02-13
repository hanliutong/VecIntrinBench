#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstring>
#include <algorithm>

#define QK5_1 32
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
    ggml_half m;
    uint8_t qh[4];
    uint8_t qs[QK5_1 / 2];
} block_q5_1;

typedef struct {
    ggml_half d;
    ggml_half s;
    int8_t qs[QK8_1];
} block_q8_1;

void ggml_vec_dot_q5_1_q8_1(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc);

// 量化到Q5_1
void quantize_q5_1(const std::vector<float>& data, std::vector<block_q5_1>& blocks) {
    const int nb = data.size() / QK5_1;
    blocks.resize(nb);
    
    for (int i = 0; i < nb; i++) {
        float min = data[i * QK5_1];
        float max = data[i * QK5_1];
        
        for (int j = 1; j < QK5_1; j++) {
            float val = data[i * QK5_1 + j];
            if (val < min) min = val;
            if (val > max) max = val;
        }
        
        const float d = (max - min) / 31.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        blocks[i].d = ggml_fp32_to_fp16(d);
        blocks[i].m = ggml_fp32_to_fp16(min);
        
        uint32_t qh = 0;
        for (int j = 0; j < QK5_1; j++) {
            int xi = (int)roundf((data[i * QK5_1 + j] - min) * id);
            xi = std::max(0, std::min(31, xi));
            
            // Store low 4 bits
            if (j < QK5_1 / 2) {
                blocks[i].qs[j] = (blocks[i].qs[j] & 0xF0) | (xi & 0x0F);
            } else {
                blocks[i].qs[j - QK5_1/2] = (blocks[i].qs[j - QK5_1/2] & 0x0F) | ((xi & 0x0F) << 4);
            }
            
            // Store high bit (5th bit)
            if (xi & 0x10) {
                qh |= (1u << j);
            }
        }
        
        memcpy(blocks[i].qh, &qh, sizeof(qh));
    }
}

// 量化到Q8_1
static void quantize_q8_1(const std::vector<float>& data, std::vector<block_q8_1>& blocks) {
    const int nb = data.size() / QK8_1;
    blocks.resize(nb);
    
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK8_1; j++) {
            float val = std::abs(data[i * QK8_1 + j]);
            if (val > amax) amax = val;
        }
        
        const float d = amax / 127.0f;
        const float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        blocks[i].d = ggml_fp32_to_fp16(d);
        
        int sum = 0;
        for (int j = 0; j < QK8_1; j++) {
            int8_t q = (int8_t)roundf(data[i * QK8_1 + j] * id);
            blocks[i].qs[j] = q;
            sum += q;
        }
        
        // s = d * sum(qs)
        blocks[i].s = ggml_fp32_to_fp16(d * sum);
    }
}

// 标量浮点点积（用于参考）
static float scalar_dot_product(const std::vector<float>& a, const std::vector<float>& b) {
    float sum = 0.0f;
    for (size_t i = 0; i < a.size(); i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

TEST(LlamaVecDotQ5_1Q8_1Test, BasicDotProduct) {
    const int n = 256;  // 8 blocks
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    srand(time(NULL));
    
    // 生成随机向量
    for (int i = 0; i < n; i++) {
        vec_a[i] = ((float)rand() / RAND_MAX) * 10.0f - 5.0f;
        vec_b[i] = ((float)rand() / RAND_MAX) * 10.0f - 5.0f;
    }
    
    // 量化
    std::vector<block_q5_1> q5_blocks;
    std::vector<block_q8_1> q8_blocks;
    quantize_q5_1(vec_a, q5_blocks);
    quantize_q8_1(vec_b, q8_blocks);
    
    // 计算量化点积
    float result = 0.0f;
    ggml_vec_dot_q5_1_q8_1(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    // 计算参考值
    float reference = scalar_dot_product(vec_a, vec_b);
    
    // 由于量化误差，允许较大的相对误差
    float relative_error = std::abs(result - reference) / (std::abs(reference) + 1e-6f);
    EXPECT_LT(relative_error, 0.8f) << "Result: " << result << ", Reference: " << reference;
}

TEST(LlamaVecDotQ5_1Q8_1Test, ZeroVectors) {
    const int n = 128;
    std::vector<float> vec_a(n, 0.0f);
    std::vector<float> vec_b(n, 0.0f);
    
    std::vector<block_q5_1> q5_blocks;
    std::vector<block_q8_1> q8_blocks;
    quantize_q5_1(vec_a, q5_blocks);
    quantize_q8_1(vec_b, q8_blocks);
    
    float result = 0.0f;
    ggml_vec_dot_q5_1_q8_1(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    EXPECT_NEAR(result, 0.0f, 1e-5f);
}

TEST(LlamaVecDotQ5_1Q8_1Test, UniformVectors) {
    const int n = 64;
    std::vector<float> vec_a(n, 3.0f);
    std::vector<float> vec_b(n, 2.0f);
    
    std::vector<block_q5_1> q5_blocks;
    std::vector<block_q8_1> q8_blocks;
    quantize_q5_1(vec_a, q5_blocks);
    quantize_q8_1(vec_b, q8_blocks);
    
    float result = 0.0f;
    ggml_vec_dot_q5_1_q8_1(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    float reference = 3.0f * 2.0f * n;
    EXPECT_NEAR(result, reference, reference * 0.15f);
}

TEST(LlamaVecDotQ5_1Q8_1Test, LargeVectors) {
    const int n = 1024;
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    for (int i = 0; i < n; i++) {
        vec_a[i] = sin(i * 0.1f);
        vec_b[i] = cos(i * 0.1f);
    }
    
    std::vector<block_q5_1> q5_blocks;
    std::vector<block_q8_1> q8_blocks;
    quantize_q5_1(vec_a, q5_blocks);
    quantize_q8_1(vec_b, q8_blocks);
    
    float result = 0.0f;
    ggml_vec_dot_q5_1_q8_1(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    float reference = scalar_dot_product(vec_a, vec_b);
    float relative_error = std::abs(result - reference) / (std::abs(reference) + 1e-6f);
    EXPECT_LT(relative_error, 0.15f);
}
