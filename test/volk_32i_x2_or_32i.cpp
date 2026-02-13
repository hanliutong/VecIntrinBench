#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void volk_32i_x2_or_32i(int32_t* cVector, const int32_t* aVector, const int32_t* bVector, unsigned int num_points);

TEST(V32iX2Or32i, Size1) {
    int32_t a[1] = {0xF0};
    int32_t b[1] = {0x0F};
    int32_t c[1];
    volk_32i_x2_or_32i(c, a, b, 1);
    EXPECT_EQ(c[0], 0xFF);
}

TEST(V32iX2Or32i, Size7) {
    std::vector<int32_t> a(7), b(7), c(7);
    for (int i = 0; i < 7; i++) {
        a[i] = 0xFF00;
        b[i] = 0x00FF;
    }
    volk_32i_x2_or_32i(c.data(), a.data(), b.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(c[i], 0xFFFF);
    }
}

TEST(V32iX2Or32i, Size64) {
    std::vector<int32_t> a(64), b(64), c(64);
    for (int i = 0; i < 64; i++) {
        a[i] = 0xAAAAAAAA;
        b[i] = 0x55555555;
    }
    volk_32i_x2_or_32i(c.data(), a.data(), b.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(c[i], -1);
    }
}

TEST(V32iX2Or32i, Size1000) {
    std::vector<int32_t> a(1000), b(1000), c(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = 0xFFFF0000;
        b[i] = 0x0000FFFF;
    }
    volk_32i_x2_or_32i(c.data(), a.data(), b.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(c[i], -1);
    }
}
