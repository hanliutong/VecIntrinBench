#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>

extern void volk_32u_byteswap(uint32_t* intsToSwap, unsigned int num_points);

TEST(V32uByteswap, Size1) {
    uint32_t data[1] = {0x12345678};
    volk_32u_byteswap(data, 1);
    EXPECT_EQ(data[0], 0x78563412U);
}

TEST(V32uByteswap, Size7) {
    std::vector<uint32_t> data(7);
    for (int i = 0; i < 7; i++) {
        data[i] = 0x12345678 + i;
    }
    volk_32u_byteswap(data.data(), 7);
    EXPECT_EQ(data[0], 0x78563412U);
    EXPECT_EQ(data[1], 0x79563412U);
}

TEST(V32uByteswap, Size64) {
    std::vector<uint32_t> data(64);
    for (int i = 0; i < 64; i++) {
        data[i] = 0xAABBCCDD;
    }
    volk_32u_byteswap(data.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(data[i], 0xDDCCBBAAU);
    }
}

TEST(V32uByteswap, Size1000) {
    std::vector<uint32_t> data(1000);
    for (int i = 0; i < 1000; i++) {
        data[i] = 0x01020304;
    }
    volk_32u_byteswap(data.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(data[i], 0x04030201U);
    }
}
