#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_16u_byteswap(uint16_t* intsToSwap, unsigned int num_points);

TEST(Volk16uByteswap, Size1)
{
    std::vector<uint16_t> data(1);
    data[0] = 0x1234;
    volk_16u_byteswap(data.data(), 1);
    EXPECT_EQ(data[0], 0x3412);
}

TEST(Volk16uByteswap, Size7)
{
    std::vector<uint16_t> data(7);
    for (int i = 0; i < 7; i++) {
        data[i] = 0x1000 + i;
    }
    volk_16u_byteswap(data.data(), 7);
    for (int i = 0; i < 7; i++) {
        uint16_t expected = ((0x1000 + i) >> 8) | ((0x1000 + i) << 8);
        EXPECT_EQ(data[i], expected);
    }
}

TEST(Volk16uByteswap, Size64)
{
    std::vector<uint16_t> data(64);
    for (int i = 0; i < 64; i++) {
        data[i] = 0xAB00 + i;
    }
    volk_16u_byteswap(data.data(), 64);
    for (int i = 0; i < 64; i++) {
        uint16_t expected = ((0xAB00 + i) >> 8) | ((0xAB00 + i) << 8);
        EXPECT_EQ(data[i], expected);
    }
}

TEST(Volk16uByteswap, Size1000)
{
    std::vector<uint16_t> data(1000);
    for (int i = 0; i < 1000; i++) {
        data[i] = 0x1234 + (i % 256);
    }
    volk_16u_byteswap(data.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        uint16_t orig = 0x1234 + (i % 256);
        uint16_t expected = ((orig >> 8) & 0xFF) | ((orig << 8) & 0xFF00);
        EXPECT_EQ(data[i], expected);
    }
}
