#include <gtest/gtest.h>
#include <vector>
#include <cmath>


void volk_32f_sin_32f(float* bVector, const float* aVector, unsigned int num_points);

TEST(Volk32fSin32f, Size1) {
    std::vector<float> input = {0.0f};
    std::vector<float> output(1);
    
    volk_32f_sin_32f(output.data(), input.data(), 1);
    EXPECT_NEAR(output[0], 0.0f, 1e-5);
}

TEST(Volk32fSin32f, Size7) {
    std::vector<float> input = {0.0f, M_PI/6, M_PI/4, M_PI/3, M_PI/2, M_PI, 2*M_PI};
    std::vector<float> output(7);
    
    volk_32f_sin_32f(output.data(), input.data(), 7);
    
    EXPECT_NEAR(output[0], 0.0f, 1e-5);
    EXPECT_NEAR(output[1], 0.5f, 1e-5);
    EXPECT_NEAR(output[2], 0.707106f, 1e-5);
    EXPECT_NEAR(output[3], 0.866025f, 1e-5);
    EXPECT_NEAR(output[4], 1.0f, 1e-5);
    EXPECT_NEAR(output[5], 0.0f, 1e-5);
    EXPECT_NEAR(output[6], 0.0f, 1e-5);
}

TEST(Volk32fSin32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i) * M_PI / 32.0f;
    }
    
    volk_32f_sin_32f(output.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(output[i], sinf(input[i]), 1e-5);
    }
}

TEST(Volk32fSin32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i) * 2.0f * M_PI / 1000.0f;
    }
    
    volk_32f_sin_32f(output.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(output[i], sinf(input[i]), 1e-5);
    }
}
