#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_reciprocal_32f(float* out, const float* in, unsigned int num_points);

TEST(Volk32fReciprocal32f, Size1) {
    std::vector<float> input = {4.0f};
    std::vector<float> output(1);
    
    volk_32f_reciprocal_32f(output.data(), input.data(), 1);
    EXPECT_NEAR(output[0], 0.25f, 1e-6f);
}

TEST(Volk32fReciprocal32f, Size7) {
    std::vector<float> input = {1.0f, 2.0f, 4.0f, 5.0f, 8.0f, 10.0f, 20.0f};
    std::vector<float> output(7);
    std::vector<float> expected = {1.0f, 0.5f, 0.25f, 0.2f, 0.125f, 0.1f, 0.05f};
    
    volk_32f_reciprocal_32f(output.data(), input.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-6f);
    }
}

TEST(Volk32fReciprocal32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_reciprocal_32f(output.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        float expected = 1.0f / static_cast<float>(i + 1);
        EXPECT_NEAR(output[i], expected, 1e-6f);
    }
}

TEST(Volk32fReciprocal32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_reciprocal_32f(output.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        float expected = 1.0f / static_cast<float>(i + 1);
        EXPECT_NEAR(output[i], expected, 1e-6f);
    }
}
