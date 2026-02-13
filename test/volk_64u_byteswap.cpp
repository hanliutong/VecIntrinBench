#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

extern void volk_64u_byteswap(uint64_t* intsToSwap, unsigned int num_points);

TEST(V64uByteswap, Size1) {
    uint64_t data[1] = {0x0123456789ABCDEFULL};
    volk_64u_byteswap(data, 1);
    EXPECT_EQ(data[0], 0xEFCDAB8967452301ULL);
}

TEST(V64uByteswap, Size7) {
    std::vector<uint64_t> data(7);
    for (int i = 0; i < 7; i++) {
        data[i] = 0x0123456789ABCDEFULL;
    }
    volk_64u_byteswap(data.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(data[i], 0xEFCDAB8967452301ULL);
    }
}

TEST(V64uByteswap, Size64) {
    std::vector<uint64_t> data(64);
    for (int i = 0; i < 64; i++) {
        data[i] = 0x0102030405060708ULL;
    }
    volk_64u_byteswap(data.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(data[i], 0x0807060504030201ULL);
    }
}

TEST(V64uByteswap, Size1000) {
    std::vector<uint64_t> data(1000);
    for (int i = 0; i < 1000; i++) {
        data[i] = 0xFFFFFFFF00000000ULL;
    }
    volk_64u_byteswap(data.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(data[i], 0x00000000FFFFFFFFULL);
    }
}
