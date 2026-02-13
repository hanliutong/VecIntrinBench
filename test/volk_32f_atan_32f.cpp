#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_atan_32f(float* out, const float* in, unsigned int num_points);

TEST(Volk32fAtan32f, Size1) {
    std::vector<float> input(1);
    std::vector<float> result(1);
    
    input[0] = 1.0f;
    
    volk_32f_atan_32f(result.data(), input.data(), 1);
    
    EXPECT_NEAR(result[0], atanf(1.0f), 1e-4);
}

TEST(Volk32fAtan32f, Size7) {
    std::vector<float> input(7);
    std::vector<float> result(7);
    std::vector<float> expected(7);
    
    for (int i = 0; i < 7; i++) {
        input[i] = static_cast<float>(i) - 3.0f;
        expected[i] = atanf(input[i]);
    }
    
    volk_32f_atan_32f(result.data(), input.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-4);
    }
}

TEST(Volk32fAtan32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> result(64);
    std::vector<float> expected(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i % 10) * 0.1f - 0.5f;
        expected[i] = atanf(input[i]);
    }
    
    volk_32f_atan_32f(result.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-4);
    }
}

TEST(Volk32fAtan32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> result(1000);
    std::vector<float> expected(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i % 100) * 0.01f - 0.5f;
        expected[i] = atanf(input[i]);
    }
    
    volk_32f_atan_32f(result.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-4);
    }
}
