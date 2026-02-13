#include <gtest/gtest.h>
#include <vector>

void volk_32f_s32f_x2_clamp_32f(float* out,
                                 const float* in,
                                 const float min,
                                 const float max,
                                 unsigned int num_points);

TEST(Volk32fS32fX2Clamp32f, Size1) {
    std::vector<float> input = {5.0f};
    std::vector<float> output(1);
    
    volk_32f_s32f_x2_clamp_32f(output.data(), input.data(), 0.0f, 10.0f, 1);
    EXPECT_FLOAT_EQ(output[0], 5.0f);
}

TEST(Volk32fS32fX2Clamp32f, Size7) {
    std::vector<float> input = {-5.0f, 0.0f, 5.0f, 10.0f, 15.0f, 20.0f, 25.0f};
    std::vector<float> output(7);
    
    volk_32f_s32f_x2_clamp_32f(output.data(), input.data(), 0.0f, 10.0f, 7);
    
    EXPECT_FLOAT_EQ(output[0], 0.0f);
    EXPECT_FLOAT_EQ(output[1], 0.0f);
    EXPECT_FLOAT_EQ(output[2], 5.0f);
    EXPECT_FLOAT_EQ(output[3], 10.0f);
    EXPECT_FLOAT_EQ(output[4], 10.0f);
    EXPECT_FLOAT_EQ(output[5], 10.0f);
    EXPECT_FLOAT_EQ(output[6], 10.0f);
}

TEST(Volk32fS32fX2Clamp32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i - 32);
    }
    
    volk_32f_s32f_x2_clamp_32f(output.data(), input.data(), -10.0f, 10.0f, 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_GE(output[i], -10.0f);
        EXPECT_LE(output[i], 10.0f);
    }
}

TEST(Volk32fS32fX2Clamp32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i - 500);
    }
    
    volk_32f_s32f_x2_clamp_32f(output.data(), input.data(), -100.0f, 100.0f, 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_GE(output[i], -100.0f);
        EXPECT_LE(output[i], 100.0f);
    }
}
