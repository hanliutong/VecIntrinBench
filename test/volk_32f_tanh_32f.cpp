#include <gtest/gtest.h>
#include <vector>
#include <cmath>

void volk_32f_tanh_32f(float* cVector, const float* aVector, unsigned int num_points);

TEST(Volk32fTanh32f, Size1) {
    std::vector<float> input = {0.0f};
    std::vector<float> output(1);
    
    volk_32f_tanh_32f(output.data(), input.data(), 1);
    EXPECT_NEAR(output[0], 0.0f, 1e-3);
}

TEST(Volk32fTanh32f, Size7) {
    std::vector<float> input = {0.0f, 0.5f, 1.0f, -0.5f, -1.0f, 2.0f, -2.0f};
    std::vector<float> output(7);
    std::vector<float> expected(7);
    
    for (int i = 0; i < 7; i++) {
        expected[i] = tanhf(input[i]);
    }
    
    volk_32f_tanh_32f(output.data(), input.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-3);
    }
}

TEST(Volk32fTanh32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    std::vector<float> expected(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = (float)(i - 32) * 0.1f;
        expected[i] = tanhf(input[i]);
    }
    
    volk_32f_tanh_32f(output.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-3);
    }
}

TEST(Volk32fTanh32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    std::vector<float> expected(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = (float)(i - 500) * 0.01f;
        expected[i] = tanhf(input[i]);
    }
    
    volk_32f_tanh_32f(output.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-3);
    }
}
