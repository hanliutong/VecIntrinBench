#include <gtest/gtest.h>
#include <cmath>
#include <vector>

extern float fvec_L1(const float* x, const float* y, size_t d);

TEST(KnowhereL1Test, SmallDim) {
    std::vector<float> x = {1.0f, 2.0f, 3.0f, 4.0f};
    std::vector<float> y = {2.0f, 3.0f, 4.0f, 5.0f};
    size_t d = 4;
    
    float result = fvec_L1(x.data(), y.data(), d);
    float expected = std::abs(1.0f-2.0f) + std::abs(2.0f-3.0f) + 
                     std::abs(3.0f-4.0f) + std::abs(4.0f-5.0f);
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereL1Test, Dim8) {
    std::vector<float> x(8);
    std::vector<float> y(8);
    for (size_t i = 0; i < 8; i++) {
        x[i] = static_cast<float>(i + 1);
        y[i] = static_cast<float>(i + 2);
    }
    
    float result = fvec_L1(x.data(), y.data(), 8);
    float expected = 0.0f;
    for (size_t i = 0; i < 8; i++) {
        expected += std::abs(x[i] - y[i]);
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereL1Test, Dim16) {
    std::vector<float> x(16);
    std::vector<float> y(16);
    for (size_t i = 0; i < 16; i++) {
        x[i] = static_cast<float>(i + 1) * 0.5f;
        y[i] = static_cast<float>(i + 1) * 1.5f;
    }
    
    float result = fvec_L1(x.data(), y.data(), 16);
    float expected = 0.0f;
    for (size_t i = 0; i < 16; i++) {
        expected += std::abs(x[i] - y[i]);
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereL1Test, LargeDim) {
    size_t d = 128;
    std::vector<float> x(d);
    std::vector<float> y(d);
    for (size_t i = 0; i < d; i++) {
        x[i] = static_cast<float>(i % 10) / 10.0f;
        y[i] = static_cast<float>((i + 3) % 7) / 7.0f;
    }
    
    float result = fvec_L1(x.data(), y.data(), d);
    float expected = 0.0f;
    for (size_t i = 0; i < d; i++) {
        expected += std::abs(x[i] - y[i]);
    }
    
    EXPECT_NEAR(result, expected, 1e-5 * std::abs(expected));
}

TEST(KnowhereL1Test, SameVectors) {
    size_t d = 32;
    std::vector<float> x(d);
    for (size_t i = 0; i < d; i++) {
        x[i] = static_cast<float>(i) / 10.0f;
    }
    
    float result = fvec_L1(x.data(), x.data(), d);
    EXPECT_FLOAT_EQ(result, 0.0f);
}
