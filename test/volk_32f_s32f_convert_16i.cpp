#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <cstdint>

void volk_32f_s32f_convert_16i(int16_t* outputVector,
                                const float* inputVector,
                                const float scalar,
                                unsigned int num_points);

TEST(Volk32fS32fConvert16i, Size1) {
    std::vector<float> input = {1.5f};
    std::vector<int16_t> output(1);
    float scalar = 100.0f;
    
    volk_32f_s32f_convert_16i(output.data(), input.data(), scalar, 1);
    EXPECT_EQ(output[0], 150);
}

TEST(Volk32fS32fConvert16i, Size7) {
    std::vector<float> input = {0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 2.0f, -2.0f};
    std::vector<int16_t> output(7);
    float scalar = 100.0f;
    
    volk_32f_s32f_convert_16i(output.data(), input.data(), scalar, 7);
    EXPECT_EQ(output[0], 0);
    EXPECT_EQ(output[1], 100);
    EXPECT_EQ(output[2], -100);
    EXPECT_EQ(output[3], 50);
    EXPECT_EQ(output[4], -50);
    EXPECT_EQ(output[5], 200);
    EXPECT_EQ(output[6], -200);
}

TEST(Volk32fS32fConvert16i, Size64) {
    std::vector<float> input(64);
    std::vector<int16_t> output(64);
    float scalar = 10.0f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i - 32);
    }
    
    volk_32f_s32f_convert_16i(output.data(), input.data(), scalar, 64);
    
    for (int i = 0; i < 64; i++) {
        int16_t expected = static_cast<int16_t>(std::round((i - 32) * scalar));
        EXPECT_EQ(output[i], expected);
    }
}

TEST(Volk32fS32fConvert16i, Size1000) {
    std::vector<float> input(1000);
    std::vector<int16_t> output(1000);
    float scalar = 50.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i - 500) / 10.0f;
    }
    
    volk_32f_s32f_convert_16i(output.data(), input.data(), scalar, 1000);
    
    for (int i = 0; i < 1000; i++) {
        float val = input[i] * scalar;
        int16_t expected;
        if (val > 32767.0f) expected = 32767;
        else if (val < -32768.0f) expected = -32768;
        else expected = static_cast<int16_t>(std::round(val));
        EXPECT_EQ(output[i], expected);
    }
}
