#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_32f_s32f_convert_8i(int8_t* outputVector,
                                     const float* inputVector,
                                     const float scalar,
                                     unsigned int num_points);

TEST(Volk32fS32fConvert8i, Size1) {
    std::vector<float> input = {1.0f};
    std::vector<int8_t> output(1);
    float scalar = 100.0f;
    
    volk_32f_s32f_convert_8i(output.data(), input.data(), scalar, 1);
    EXPECT_EQ(output[0], 100);
}

TEST(Volk32fS32fConvert8i, Size7) {
    std::vector<float> input = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f};
    std::vector<int8_t> output(7);
    float scalar = 100.0f;
    
    volk_32f_s32f_convert_8i(output.data(), input.data(), scalar, 7);
    
    EXPECT_EQ(output[0], 10);
    EXPECT_EQ(output[1], 20);
    EXPECT_EQ(output[2], 30);
    EXPECT_EQ(output[3], 40);
    EXPECT_EQ(output[4], 50);
    EXPECT_EQ(output[5], 60);
    EXPECT_EQ(output[6], 70);
}

TEST(Volk32fS32fConvert8i, Size64) {
    std::vector<float> input(64);
    std::vector<int8_t> output(64);
    float scalar = 1.0f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i - 32);
    }
    
    volk_32f_s32f_convert_8i(output.data(), input.data(), scalar, 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(output[i], static_cast<int8_t>(i - 32));
    }
}

TEST(Volk32fS32fConvert8i, Size1000) {
    std::vector<float> input(1000);
    std::vector<int8_t> output(1000);
    float scalar = 1.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>((i % 255) - 128);
    }
    
    volk_32f_s32f_convert_8i(output.data(), input.data(), scalar, 1000);
    
    for (int i = 0; i < 1000; i++) {
        int8_t expected = static_cast<int8_t>((i % 255) - 128);
        EXPECT_EQ(output[i], expected);
    }
}

