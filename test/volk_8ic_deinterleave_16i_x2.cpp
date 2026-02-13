#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void volk_8ic_deinterleave_16i_x2(int16_t* iBuffer, int16_t* qBuffer, const int8_t* complexVector, unsigned int num_points);

TEST(V8icDeinterleave16iX2, Size1) {
    int8_t input[2] = {10, 20};
    int16_t i_out[1], q_out[1];
    volk_8ic_deinterleave_16i_x2(i_out, q_out, input, 1);
    EXPECT_EQ(i_out[0], 10 * 256);
    EXPECT_EQ(q_out[0], 20 * 256);
}

TEST(V8icDeinterleave16iX2, Size7) {
    std::vector<int8_t> input(14);
    std::vector<int16_t> i_out(7), q_out(7);
    for (int i = 0; i < 7; i++) {
        input[2*i] = (int8_t)(i * 10);
        input[2*i+1] = (int8_t)(i * 20);
    }
    volk_8ic_deinterleave_16i_x2(i_out.data(), q_out.data(), input.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 256);
        EXPECT_EQ(q_out[i], input[2*i+1] * 256);
    }
}

TEST(V8icDeinterleave16iX2, Size64) {
    std::vector<int8_t> input(128);
    std::vector<int16_t> i_out(64), q_out(64);
    for (int i = 0; i < 64; i++) {
        input[2*i] = (int8_t)(i - 32);
        input[2*i+1] = (int8_t)(64 - i);
    }
    volk_8ic_deinterleave_16i_x2(i_out.data(), q_out.data(), input.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 256);
        EXPECT_EQ(q_out[i], input[2*i+1] * 256);
    }
}

TEST(V8icDeinterleave16iX2, Size1000) {
    std::vector<int8_t> input(2000);
    std::vector<int16_t> i_out(1000), q_out(1000);
    for (int i = 0; i < 1000; i++) {
        input[2*i] = (int8_t)(i % 256 - 128);
        input[2*i+1] = (int8_t)((i * 3) % 256 - 128);
    }
    volk_8ic_deinterleave_16i_x2(i_out.data(), q_out.data(), input.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 256);
        EXPECT_EQ(q_out[i], input[2*i+1] * 256);
    }
}
