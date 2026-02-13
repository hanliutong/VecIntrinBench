#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include <algorithm>

void volk_32f_x3_sum_of_poly_32f(float* target, float* src0, float* center_point_array, float* cutoff, unsigned int num_points);

TEST(Volk32fX3SumOfPoly32f, Size1) {
    std::vector<float> src = {2.0f};
    std::vector<float> coeffs = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    float cutoff = 0.0f;
    float result;
    
    volk_32f_x3_sum_of_poly_32f(&result, src.data(), coeffs.data(), &cutoff, 1);
    EXPECT_NEAR(result, 2.0f, 1e-5);
}

TEST(Volk32fX3SumOfPoly32f, Size7) {
    std::vector<float> src = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    std::vector<float> coeffs = {1.0f, 1.0f, 0.0f, 0.0f, 0.0f};
    float cutoff = 0.0f;
    float result;
    float expected = 0.0f;
    
    for (int i = 0; i < 7; i++) {
        float x = std::max(src[i], cutoff);
        expected += coeffs[0] * x + coeffs[1] * x * x;
    }
    
    volk_32f_x3_sum_of_poly_32f(&result, src.data(), coeffs.data(), &cutoff, 7);
    EXPECT_NEAR(result, expected, 1e-4);
}

TEST(Volk32fX3SumOfPoly32f, Size64) {
    std::vector<float> src(64);
    std::vector<float> coeffs = {1.0f, 0.5f, 0.1f, 0.01f, 2.0f};
    float cutoff = 1.0f;
    float result;
    float expected = 0.0f;
    
    for (int i = 0; i < 64; i++) {
        src[i] = static_cast<float>(i) * 0.1f;
        float x = std::max(src[i], cutoff);
        expected += coeffs[0] * x + coeffs[1] * x * x + 
                    coeffs[2] * x * x * x + coeffs[3] * x * x * x * x;
    }
    expected += 64.0f * coeffs[4];
    
    volk_32f_x3_sum_of_poly_32f(&result, src.data(), coeffs.data(), &cutoff, 64);
    EXPECT_NEAR(result, expected, 1e-3);
}

TEST(Volk32fX3SumOfPoly32f, Size1000) {
    std::vector<float> src(1000);
    std::vector<float> coeffs = {0.5f, 0.3f, 0.1f, 0.05f, 1.0f};
    float cutoff = 0.5f;
    float result;
    float expected = 0.0f;
    
    for (int i = 0; i < 1000; i++) {
        src[i] = static_cast<float>(i) * 0.01f;
        float x = std::max(src[i], cutoff);
        expected += coeffs[0] * x + coeffs[1] * x * x + 
                    coeffs[2] * x * x * x + coeffs[3] * x * x * x * x;
    }
    expected += 1000.0f * coeffs[4];
    
    volk_32f_x3_sum_of_poly_32f(&result, src.data(), coeffs.data(), &cutoff, 1000);
    // 对于1000个元素的累加，允许更大的浮点误差
    float rel_tol = std::abs(expected) * 1e-3f + 1.0f;  // 相对误差1‰ + 绝对误差1.0
    EXPECT_NEAR(result, expected, rel_tol);
}
