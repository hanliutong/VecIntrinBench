#include <gtest/gtest.h>
#include <cmath>
#include <vector>

extern float fvec_norm_L2sqr(const float* x, size_t d);

TEST(KnowhereNormL2sqrTest, SmallDim) {
    std::vector<float> x = {1.0f, 2.0f, 3.0f, 4.0f};
    size_t d = 4;
    
    float result = fvec_norm_L2sqr(x.data(), d);
    float expected = 1.0f*1.0f + 2.0f*2.0f + 3.0f*3.0f + 4.0f*4.0f;
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereNormL2sqrTest, Dim8) {
    std::vector<float> x(8);
    for (size_t i = 0; i < 8; i++) {
        x[i] = static_cast<float>(i + 1);
    }
    
    float result = fvec_norm_L2sqr(x.data(), 8);
    float expected = 0.0f;
    for (size_t i = 0; i < 8; i++) {
        expected += x[i] * x[i];
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereNormL2sqrTest, Dim16) {
    std::vector<float> x(16);
    for (size_t i = 0; i < 16; i++) {
        x[i] = static_cast<float>(i + 1) * 0.5f;
    }
    
    float result = fvec_norm_L2sqr(x.data(), 16);
    float expected = 0.0f;
    for (size_t i = 0; i < 16; i++) {
        expected += x[i] * x[i];
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereNormL2sqrTest, LargeDim) {
    size_t d = 128;
    std::vector<float> x(d);
    for (size_t i = 0; i < d; i++) {
        x[i] = static_cast<float>(i % 10) / 10.0f;
    }
    
    float result = fvec_norm_L2sqr(x.data(), d);
    float expected = 0.0f;
    for (size_t i = 0; i < d; i++) {
        expected += x[i] * x[i];
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereNormL2sqrTest, ZeroVector) {
    size_t d = 32;
    std::vector<float> x(d, 0.0f);
    
    float result = fvec_norm_L2sqr(x.data(), d);
    EXPECT_FLOAT_EQ(result, 0.0f);
}
