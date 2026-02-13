#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void volk_8ic_deinterleave_real_16i(int16_t* iBuffer, const int8_t* complexVector, unsigned int num_points);

TEST(V8icDeinterleaveReal16i, Size1) {
    int8_t input[2] = {10, 20};
    int16_t i_out[1];
    volk_8ic_deinterleave_real_16i(i_out, input, 1);
    EXPECT_EQ(i_out[0], 10 * 128);
}

TEST(V8icDeinterleaveReal16i, Size7) {
    std::vector<int8_t> input(14);
    std::vector<int16_t> i_out(7);
    for (int i = 0; i < 7; i++) {
        input[2*i] = (int8_t)(i * 10);
        input[2*i+1] = (int8_t)(i * 20);
    }
    volk_8ic_deinterleave_real_16i(i_out.data(), input.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 128);
    }
}

TEST(V8icDeinterleaveReal16i, Size64) {
    std::vector<int8_t> input(128);
    std::vector<int16_t> i_out(64);
    for (int i = 0; i < 64; i++) {
        input[2*i] = (int8_t)(i - 32);
        input[2*i+1] = (int8_t)(64 - i);
    }
    volk_8ic_deinterleave_real_16i(i_out.data(), input.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 128);
    }
}

TEST(V8icDeinterleaveReal16i, Size1000) {
    std::vector<int8_t> input(2000);
    std::vector<int16_t> i_out(1000);
    for (int i = 0; i < 1000; i++) {
        input[2*i] = (int8_t)(i % 256 - 128);
        input[2*i+1] = (int8_t)((i * 3) % 256 - 128);
    }
    volk_8ic_deinterleave_real_16i(i_out.data(), input.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(i_out[i], input[2*i] * 128);
    }
}
