#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_8i_convert_16i(int16_t* outputVector, const int8_t* inputVector, unsigned int num_points);

TEST(V8iConvert16i, Size1) {
    int8_t input[1] = {127};
    int16_t output[1];
    volk_8i_convert_16i(output, input, 1);
    EXPECT_EQ(output[0], 127 * 256);
}

TEST(V8iConvert16i, Size7) {
    int8_t input[7] = {1, -1, 127, -128, 0, 64, -64};
    int16_t output[7];
    volk_8i_convert_16i(output, input, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(output[i], input[i] * 256);
    }
}

TEST(V8iConvert16i, Size64) {
    std::vector<int8_t> input(64);
    std::vector<int16_t> output(64);
    for (int i = 0; i < 64; i++) {
        input[i] = (i % 2 == 0) ? (i - 32) : -(i - 32);
    }
    volk_8i_convert_16i(output.data(), input.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(output[i], input[i] * 256);
    }
}

TEST(V8iConvert16i, Size1000) {
    std::vector<int8_t> input(1000);
    std::vector<int16_t> output(1000);
    for (int i = 0; i < 1000; i++) {
        input[i] = (int8_t)(i % 256 - 128);
    }
    volk_8i_convert_16i(output.data(), input.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(output[i], input[i] * 256);
    }
}
