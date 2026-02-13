#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_log2_32f(float* bVector, const float* aVector, unsigned int num_points);

TEST(Volk32fLog232f, Size1) {
    std::vector<float> input = {8.0f};
    std::vector<float> output(1);
    
    volk_32f_log2_32f(output.data(), input.data(), 1);
    EXPECT_NEAR(output[0], 3.0f, 1e-5f);
}

TEST(Volk32fLog232f, Size7) {
    std::vector<float> input = {1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 64.0f};
    std::vector<float> output(7);
    std::vector<float> expected = {0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
    
    volk_32f_log2_32f(output.data(), input.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-5f);
    }
}

TEST(Volk32fLog232f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_log2_32f(output.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        float expected = log2f(static_cast<float>(i + 1));
        EXPECT_NEAR(output[i], expected, 1e-3f);
    }
}

TEST(Volk32fLog232f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_log2_32f(output.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        float expected = log2f(static_cast<float>(i + 1));
        EXPECT_NEAR(output[i], expected, 1e-3f);
    }
}
