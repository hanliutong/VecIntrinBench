#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <algorithm>

extern void volk_8i_x2_add_saturated_8i(int8_t* outVector, const int8_t* inVectorA, const int8_t* inVectorB, unsigned int num_points);

static int8_t saturate_add(int8_t a, int8_t b) {
    int16_t sum = (int16_t)a + (int16_t)b;
    return (int8_t)std::max((int16_t)-128, std::min((int16_t)127, sum));
}

TEST(V8iX2AddSaturated8i, Size1) {
    int8_t a[1] = {100};
    int8_t b[1] = {50};
    int8_t result[1];
    volk_8i_x2_add_saturated_8i(result, a, b, 1);
    EXPECT_EQ(result[0], 127);
}

TEST(V8iX2AddSaturated8i, Size7) {
    int8_t a[7] = {100, -100, 0, 127, -128, 50, -50};
    int8_t b[7] = {50, -50, 0, 1, -1, 77, -77};
    int8_t result[7];
    volk_8i_x2_add_saturated_8i(result, a, b, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(result[i], saturate_add(a[i], b[i]));
    }
}

TEST(V8iX2AddSaturated8i, Size64) {
    std::vector<int8_t> a(64), b(64), result(64);
    for (int i = 0; i < 64; i++) {
        a[i] = (int8_t)(i * 4 - 128);
        b[i] = (int8_t)(i * 2 - 64);
    }
    volk_8i_x2_add_saturated_8i(result.data(), a.data(), b.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(result[i], saturate_add(a[i], b[i]));
    }
}

TEST(V8iX2AddSaturated8i, Size1000) {
    std::vector<int8_t> a(1000), b(1000), result(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = (int8_t)(i % 256 - 128);
        b[i] = (int8_t)((i * 7) % 256 - 128);
    }
    volk_8i_x2_add_saturated_8i(result.data(), a.data(), b.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(result[i], saturate_add(a[i], b[i]));
    }
}
