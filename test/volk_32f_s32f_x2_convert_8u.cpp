#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include <cstdint>

void volk_32f_s32f_x2_convert_8u(uint8_t* outputVector,
                                  const float* inputVector,
                                  const float scale,
                                  const float bias,
                                  unsigned int num_points);

TEST(Volk32fS32fX2Convert8u, Size1) {
    std::vector<float> input = {0.5f};
    std::vector<uint8_t> output(1);
    
    volk_32f_s32f_x2_convert_8u(output.data(), input.data(), 100.0f, 50.0f, 1);
    EXPECT_EQ(output[0], 100);
}

TEST(Volk32fS32fX2Convert8u, Size7) {
    std::vector<float> input = {0.0f, 0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
    std::vector<uint8_t> output(7);
    
    volk_32f_s32f_x2_convert_8u(output.data(), input.data(), 50.0f, 0.0f, 7);
    
    EXPECT_EQ(output[0], 0);
    EXPECT_EQ(output[1], 25);
    EXPECT_EQ(output[2], 50);
    EXPECT_EQ(output[3], 75);
    EXPECT_EQ(output[4], 100);
    EXPECT_EQ(output[5], 125);
    EXPECT_EQ(output[6], 150);
}

TEST(Volk32fS32fX2Convert8u, Size64) {
    std::vector<float> input(64);
    std::vector<uint8_t> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i) / 64.0f;
    }
    
    volk_32f_s32f_x2_convert_8u(output.data(), input.data(), 255.0f, 0.0f, 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_GE(output[i], 0);
        EXPECT_LE(output[i], 255);
    }
}

TEST(Volk32fS32fX2Convert8u, Size1000) {
    std::vector<float> input(1000);
    std::vector<uint8_t> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i) / 1000.0f;
    }
    
    volk_32f_s32f_x2_convert_8u(output.data(), input.data(), 200.0f, 50.0f, 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_GE(output[i], 0);
        EXPECT_LE(output[i], 255);
    }
}
