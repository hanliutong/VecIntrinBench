#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstring>
#include <algorithm>

#define QK_K 256
#define K_SCALE_SIZE 12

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
    ggml_half dmin;
    uint8_t scales[K_SCALE_SIZE];
    uint8_t qh[QK_K/8];
    uint8_t qs[QK_K/2];
} block_q5_K;

typedef struct {
    float d;
    int8_t qs[QK_K];
    int16_t bsums[QK_K/16];
} block_q8_K;

void ggml_vec_dot_q5_K_q8_K(int n, float * __restrict s, size_t bs, const void * __restrict vx, size_t bx, const void * __restrict vy, size_t by, int nrc);

static void quantize_q5_K_ref(const float * __restrict x, block_q5_K * __restrict y, int k) {
    const int nb = k / QK_K;
    for (int i = 0; i < nb; i++) {
        float max_val = 0.0f;
        float min_val = 0.0f;
        for (int j = 0; j < QK_K; j++) {
            if (x[i*QK_K + j] > max_val) max_val = x[i*QK_K + j];
            if (x[i*QK_K + j] < min_val) min_val = x[i*QK_K + j];
        }
        
        float d = (max_val - min_val) / 31.0f;
        float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        y[i].d = ggml_fp32_to_fp16(d);
        // dmin 存储 -min_val（正值），对应格式：sumf -= dmin * sumi
        y[i].dmin = ggml_fp32_to_fp16(-min_val);
        
        // 正确编码：让解码后 scales[0..7]=1, mins[0..7]=1
        // 逆推 kmask 变换：bytes[0..7]=0x01, bytes[8..11]=0x11
        memset(y[i].scales, 0x01, 8);
        memset(y[i].scales + 8, 0x11, 4);
        
        memset(y[i].qh, 0, QK_K/8);
        memset(y[i].qs, 0, QK_K/2);
        
        for (int j = 0; j < QK_K; j++) {
            int q = (int)roundf((x[i*QK_K + j] - min_val) * id);
            q = std::max(0, std::min(31, q));
            
            // 正确 qs 编码 (对齐标量解码逻辑):
            // 解码: qs[(j/64)*32 + l] 的低/高 nibble 对应元素 64*(j_outer) + l 和 64*(j_outer) + 32 + l
            // 即: byte = (j/64)*32 + (j%32), nibble = (j/32)%2
            int qs_byte   = (j / 64) * 32 + (j % 32);
            int qs_nibble = (j / 32) % 2;
            if (qs_nibble == 0) {
                y[i].qs[qs_byte]  = (q & 0x0F);
            } else {
                y[i].qs[qs_byte] |= ((q & 0x0F) << 4);
            }
            
            // 正确 qh 编码 (对齐标量解码逻辑):
            // 解码: hm[l] & m 对应 32*b + l, 其中 b = bit position of m
            // 即: byte = j%32, bit = j/32
            if (q & 0x10) {
                y[i].qh[j % 32] |= (1 << (j / 32));
            }
        }
    }
}

static void quantize_q8_K_ref(const float * __restrict x, block_q8_K * __restrict y, int k) {
    const int nb = k / QK_K;
    for (int i = 0; i < nb; i++) {
        float amax = 0.0f;
        for (int j = 0; j < QK_K; j++) {
            float v = std::abs(x[i*QK_K + j]);
            if (v > amax) amax = v;
        }
        
        float d = amax / 127.0f;
        float id = d > 0.0f ? 1.0f / d : 0.0f;
        
        y[i].d = d;
        
        for (int j = 0; j < QK_K; j++) {
            y[i].qs[j] = (int8_t)roundf(x[i*QK_K + j] * id);
        }
        
        memset(y[i].bsums, 0, sizeof(y[i].bsums));
        for (int j = 0; j < QK_K/16; j++) {
            int sum = 0;
            for (int l = 0; l < 16; l++) {
                sum += y[i].qs[j*16 + l];
            }
            y[i].bsums[j] = sum;
        }
    }
}

static float scalar_dot_product(const std::vector<float>& a, const std::vector<float>& b) {
    float sum = 0.0f;
    for (size_t i = 0; i < a.size(); i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

TEST(LlamaVecDotQ5_K_Q8_KTest, ZeroVectors) {
    const int n = 256;
    std::vector<float> vec_a(n, 0.0f);
    std::vector<float> vec_b(n, 0.0f);
    
    std::vector<block_q5_K> q5_blocks(n / QK_K);
    std::vector<block_q8_K> q8_blocks(n / QK_K);
    quantize_q5_K_ref(vec_a.data(), q5_blocks.data(), n);
    quantize_q8_K_ref(vec_b.data(), q8_blocks.data(), n);
    
    float result = 0.0f;
    ggml_vec_dot_q5_K_q8_K(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    EXPECT_NEAR(result, 0.0f, 1e-5f);
}

TEST(LlamaVecDotQ5_K_Q8_KTest, UniformVectors) {
    const int n = 256;
    std::vector<float> vec_a(n, 3.0f);
    std::vector<float> vec_b(n, 2.0f);
    
    std::vector<block_q5_K> q5_blocks(n / QK_K);
    std::vector<block_q8_K> q8_blocks(n / QK_K);
    quantize_q5_K_ref(vec_a.data(), q5_blocks.data(), n);
    quantize_q8_K_ref(vec_b.data(), q8_blocks.data(), n);
    
    float result = 0.0f;
    ggml_vec_dot_q5_K_q8_K(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    float reference = 3.0f * 2.0f * n;
    EXPECT_NEAR(result, reference, reference * 0.2f);
}

TEST(LlamaVecDotQ5_K_Q8_KTest, RandomData) {
    const int n = 256;
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    srand(42);
    for (int i = 0; i < n; i++) {
        vec_a[i] = ((float)rand() / RAND_MAX) * 10.0f - 5.0f;
        vec_b[i] = ((float)rand() / RAND_MAX) * 10.0f - 5.0f;
    }
    
    std::vector<block_q5_K> q5_blocks(n / QK_K);
    std::vector<block_q8_K> q8_blocks(n / QK_K);
    quantize_q5_K_ref(vec_a.data(), q5_blocks.data(), n);
    quantize_q8_K_ref(vec_b.data(), q8_blocks.data(), n);
    
    float result = 0.0f;
    ggml_vec_dot_q5_K_q8_K(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    float reference = scalar_dot_product(vec_a, vec_b);
    float relative_error = std::abs(result - reference) / (std::abs(reference) + 1e-6f);
    EXPECT_LT(relative_error, 0.15f) << "Result: " << result << ", Reference: " << reference;
}

TEST(LlamaVecDotQ5_K_Q8_KTest, LargeVectors) {
    const int n = 512;
    std::vector<float> vec_a(n);
    std::vector<float> vec_b(n);
    
    for (int i = 0; i < n; i++) {
        vec_a[i] = sin(i * 0.1f);
        vec_b[i] = cos(i * 0.1f);
    }
    
    std::vector<block_q5_K> q5_blocks(n / QK_K);
    std::vector<block_q8_K> q8_blocks(n / QK_K);
    quantize_q5_K_ref(vec_a.data(), q5_blocks.data(), n);
    quantize_q8_K_ref(vec_b.data(), q8_blocks.data(), n);
    
    float result = 0.0f;
    ggml_vec_dot_q5_K_q8_K(n, &result, 0, q5_blocks.data(), 0, q8_blocks.data(), 0, 1);
    
    float reference = scalar_dot_product(vec_a, vec_b);
    float relative_error = std::abs(result - reference) / (std::abs(reference) + 1e-6f);
    EXPECT_LT(relative_error, 0.15f);
}
