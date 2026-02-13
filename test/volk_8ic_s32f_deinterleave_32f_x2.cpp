#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_8ic_s32f_deinterleave_32f_x2(float* iBuffer, float* qBuffer, const int8_t* complexVector, const float scalar, unsigned int num_points);

TEST(V8icS32fDeinterleave32fX2, Size1) {
    int8_t input[2] = {100, 50};
    float i_out[1], q_out[1];
    float scalar = 128.0f;
    volk_8ic_s32f_deinterleave_32f_x2(i_out, q_out, input, scalar, 1);
    EXPECT_NEAR(i_out[0], 100.0f / 128.0f, 1e-6);
    EXPECT_NEAR(q_out[0], 50.0f / 128.0f, 1e-6);
}

TEST(V8icS32fDeinterleave32fX2, Size7) {
    std::vector<int8_t> input(14);
    std::vector<float> i_out(7), q_out(7);
    float scalar = 256.0f;
    for (int i = 0; i < 7; i++) {
        input[2*i] = (int8_t)(i * 10);
        input[2*i+1] = (int8_t)(i * 20);
    }
    volk_8ic_s32f_deinterleave_32f_x2(i_out.data(), q_out.data(), input.data(), scalar, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(i_out[i], input[2*i] / scalar, 1e-6);
        EXPECT_NEAR(q_out[i], input[2*i+1] / scalar, 1e-6);
    }
}

TEST(V8icS32fDeinterleave32fX2, Size64) {
    std::vector<int8_t> input(128);
    std::vector<float> i_out(64), q_out(64);
    float scalar = 100.0f;
    for (int i = 0; i < 64; i++) {
        input[2*i] = (int8_t)(i - 32);
        input[2*i+1] = (int8_t)(64 - i);
    }
    volk_8ic_s32f_deinterleave_32f_x2(i_out.data(), q_out.data(), input.data(), scalar, 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(i_out[i], input[2*i] / scalar, 1e-6);
        EXPECT_NEAR(q_out[i], input[2*i+1] / scalar, 1e-6);
    }
}

TEST(V8icS32fDeinterleave32fX2, Size1000) {
    std::vector<int8_t> input(2000);
    std::vector<float> i_out(1000), q_out(1000);
    float scalar = 200.0f;
    for (int i = 0; i < 1000; i++) {
        input[2*i] = (int8_t)(i % 256 - 128);
        input[2*i+1] = (int8_t)((i * 3) % 256 - 128);
    }
    volk_8ic_s32f_deinterleave_32f_x2(i_out.data(), q_out.data(), input.data(), scalar, 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(i_out[i], input[2*i] / scalar, 1e-6);
        EXPECT_NEAR(q_out[i], input[2*i+1] / scalar, 1e-6);
    }
}
