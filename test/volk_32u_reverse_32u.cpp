#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

extern void volk_32u_reverse_32u(uint32_t* out, const uint32_t* in, unsigned int num_points);

TEST(V32uReverse32u, Size1) {
    uint32_t in[1] = {0x12345678};
    uint32_t out[1];
    volk_32u_reverse_32u(out, in, 1);
    EXPECT_EQ(out[0], 0x1E6A2C48u);
}

TEST(V32uReverse32u, Size7) {
    std::vector<uint32_t> in(7), out(7);
    for (int i = 0; i < 7; i++) {
        in[i] = 0x00000001u << i;
    }
    volk_32u_reverse_32u(out.data(), in.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(out[i], 0x80000000u >> i);
    }
}

TEST(V32uReverse32u, Size64) {
    std::vector<uint32_t> in(64), out(64);
    for (int i = 0; i < 64; i++) {
        in[i] = 0xAAAAAAAA;
    }
    volk_32u_reverse_32u(out.data(), in.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(out[i], 0x55555555u);
    }
}

TEST(V32uReverse32u, Size1000) {
    std::vector<uint32_t> in(1000), out(1000);
    for (int i = 0; i < 1000; i++) {
        in[i] = (i & 0xFF) + 1;
    }
    volk_32u_reverse_32u(out.data(), in.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_NE(out[i], 0u);
    }
}
