#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_accumulator_s32f(float* result, const float* inputBuffer, unsigned int num_points);

TEST(Volk32fAccumulatorS32f, Size1) {
    std::vector<float> input(1);
    float result = 0.0f;
    
    input[0] = 5.0f;
    
    volk_32f_accumulator_s32f(&result, input.data(), 1);
    
    EXPECT_FLOAT_EQ(result, 5.0f);
}

TEST(Volk32fAccumulatorS32f, Size7) {
    std::vector<float> input(7);
    float result = 0.0f;
    
    for (int i = 0; i < 7; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_accumulator_s32f(&result, input.data(), 7);
    
    EXPECT_FLOAT_EQ(result, 28.0f);
}

TEST(Volk32fAccumulatorS32f, Size64) {
    std::vector<float> input(64);
    float result = 0.0f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = 1.5f;
    }
    
    volk_32f_accumulator_s32f(&result, input.data(), 64);
    
    EXPECT_NEAR(result, 96.0f, 1e-4);
}

TEST(Volk32fAccumulatorS32f, Size1000) {
    std::vector<float> input(1000);
    float result = 0.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = 0.1f;
    }
    
    volk_32f_accumulator_s32f(&result, input.data(), 1000);
    
    EXPECT_NEAR(result, 100.0f, 1e-3);
}
