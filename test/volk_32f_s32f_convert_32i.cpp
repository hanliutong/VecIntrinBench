#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <cstdint>

void volk_32f_s32f_convert_32i(int32_t* outputVector,
                                const float* inputVector,
                                const float scalar,
                                unsigned int num_points);

TEST(Volk32fS32fConvert32i, Size1) {
    std::vector<float> input = {1.5f};
    std::vector<int32_t> output(1);
    float scalar = 1000.0f;
    
    volk_32f_s32f_convert_32i(output.data(), input.data(), scalar, 1);
    EXPECT_EQ(output[0], 1500);
}

TEST(Volk32fS32fConvert32i, Size7) {
    std::vector<float> input = {0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 2.0f, -2.0f};
    std::vector<int32_t> output(7);
    float scalar = 1000.0f;
    
    volk_32f_s32f_convert_32i(output.data(), input.data(), scalar, 7);
    EXPECT_EQ(output[0], 0);
    EXPECT_EQ(output[1], 1000);
    EXPECT_EQ(output[2], -1000);
    EXPECT_EQ(output[3], 500);
    EXPECT_EQ(output[4], -500);
    EXPECT_EQ(output[5], 2000);
    EXPECT_EQ(output[6], -2000);
}

TEST(Volk32fS32fConvert32i, Size64) {
    std::vector<float> input(64);
    std::vector<int32_t> output(64);
    float scalar = 100.0f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i - 32);
    }
    
    volk_32f_s32f_convert_32i(output.data(), input.data(), scalar, 64);
    
    for (int i = 0; i < 64; i++) {
        int32_t expected = static_cast<int32_t>(std::round((i - 32) * scalar));
        EXPECT_EQ(output[i], expected);
    }
}

TEST(Volk32fS32fConvert32i, Size1000) {
    std::vector<float> input(1000);
    std::vector<int32_t> output(1000);
    float scalar = 10000.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i - 500);
    }
    
    volk_32f_s32f_convert_32i(output.data(), input.data(), scalar, 1000);
    
    for (int i = 0; i < 1000; i++) {
        int32_t expected = static_cast<int32_t>(std::round((i - 500) * scalar));
        EXPECT_EQ(output[i], expected);
    }
}
