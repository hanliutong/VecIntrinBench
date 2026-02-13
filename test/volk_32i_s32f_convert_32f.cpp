#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32i_s32f_convert_32f(float* outputVector, const int32_t* inputVector, const float scalar, unsigned int num_points);

TEST(V32iS32fConvert32f, Size1) {
    int32_t input[1] = {100};
    float output[1];
    float scalar = 10.0f;
    volk_32i_s32f_convert_32f(output, input, scalar, 1);
    EXPECT_NEAR(output[0], 10.0f, 1e-4f);
}

TEST(V32iS32fConvert32f, Size7) {
    std::vector<int32_t> input(7);
    std::vector<float> output(7);
    float scalar = 100.0f;
    for (int i = 0; i < 7; i++) {
        input[i] = i * 100;
    }
    volk_32i_s32f_convert_32f(output.data(), input.data(), scalar, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(output[i], (float)i, 1e-4f);
    }
}

TEST(V32iS32fConvert32f, Size64) {
    std::vector<int32_t> input(64);
    std::vector<float> output(64);
    float scalar = 256.0f;
    for (int i = 0; i < 64; i++) {
        input[i] = (i - 32) * 256;
    }
    volk_32i_s32f_convert_32f(output.data(), input.data(), scalar, 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(output[i], (float)(i - 32), 1e-3f);
    }
}

TEST(V32iS32fConvert32f, Size1000) {
    std::vector<int32_t> input(1000);
    std::vector<float> output(1000);
    float scalar = 1000.0f;
    for (int i = 0; i < 1000; i++) {
        input[i] = (i - 500) * 1000;
    }
    volk_32i_s32f_convert_32f(output.data(), input.data(), scalar, 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(output[i], (float)(i - 500), 1e-3f);
    }
}
