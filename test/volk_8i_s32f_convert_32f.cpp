#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_8i_s32f_convert_32f(float* outputVector, const int8_t* inputVector, const float scalar, unsigned int num_points);

TEST(V8iS32fConvert32f, Size1) {
    int8_t input[1] = {100};
    float output[1];
    float scalar = 128.0f;
    volk_8i_s32f_convert_32f(output, input, scalar, 1);
    EXPECT_NEAR(output[0], 100.0f / 128.0f, 1e-6);
}

TEST(V8iS32fConvert32f, Size7) {
    int8_t input[7] = {1, -1, 127, -128, 0, 64, -64};
    float output[7];
    float scalar = 128.0f;
    volk_8i_s32f_convert_32f(output, input, scalar, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(output[i], input[i] / scalar, 1e-6);
    }
}

TEST(V8iS32fConvert32f, Size64) {
    std::vector<int8_t> input(64);
    std::vector<float> output(64);
    float scalar = 256.0f;
    for (int i = 0; i < 64; i++) {
        input[i] = (int8_t)(i - 32);
    }
    volk_8i_s32f_convert_32f(output.data(), input.data(), scalar, 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(output[i], input[i] / scalar, 1e-6);
    }
}

TEST(V8iS32fConvert32f, Size1000) {
    std::vector<int8_t> input(1000);
    std::vector<float> output(1000);
    float scalar = 100.0f;
    for (int i = 0; i < 1000; i++) {
        input[i] = (int8_t)(i % 200 - 100);
    }
    volk_8i_s32f_convert_32f(output.data(), input.data(), scalar, 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(output[i], input[i] / scalar, 1e-6);
    }
}
