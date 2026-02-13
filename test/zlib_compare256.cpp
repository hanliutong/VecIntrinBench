#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include <cstring>

extern uint32_t zlib_compare256(const uint8_t *src0, const uint8_t *src1);

class ZlibCompare256Test : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
    
    uint32_t reference_compare256(const uint8_t *src0, const uint8_t *src1) {
        for (uint32_t i = 0; i < 256; i++) {
            if (src0[i] != src1[i]) {
                return i;
            }
        }
        return 256;
    }
};

TEST_F(ZlibCompare256Test, IdenticalBuffers) {
    std::vector<uint8_t> buf0(256);
    std::vector<uint8_t> buf1(256);
    
    for (size_t i = 0; i < 256; i++) {
        buf0[i] = buf1[i] = static_cast<uint8_t>(i);
    }
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    uint32_t expected = reference_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, expected);
    EXPECT_EQ(result, 256u);
}

TEST_F(ZlibCompare256Test, DifferAtFirst) {
    std::vector<uint8_t> buf0(256, 0x00);
    std::vector<uint8_t> buf1(256, 0x00);
    buf1[0] = 0x01;
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    uint32_t expected = reference_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, expected);
    EXPECT_EQ(result, 0u);
}

TEST_F(ZlibCompare256Test, DifferAtLast) {
    std::vector<uint8_t> buf0(256, 0x00);
    std::vector<uint8_t> buf1(256, 0x00);
    buf1[255] = 0x01;
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    uint32_t expected = reference_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, expected);
    EXPECT_EQ(result, 255u);
}

TEST_F(ZlibCompare256Test, DifferAtMiddle) {
    std::vector<uint8_t> buf0(256, 0xAA);
    std::vector<uint8_t> buf1(256, 0xAA);
    buf1[128] = 0xBB;
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    uint32_t expected = reference_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, expected);
    EXPECT_EQ(result, 128u);
}

TEST_F(ZlibCompare256Test, DifferAtVarious) {
    for (uint32_t diff_pos = 0; diff_pos < 256; diff_pos++) {
        std::vector<uint8_t> buf0(256, 0x55);
        std::vector<uint8_t> buf1(256, 0x55);
        buf1[diff_pos] = 0x66;
        
        uint32_t result = zlib_compare256(buf0.data(), buf1.data());
        uint32_t expected = reference_compare256(buf0.data(), buf1.data());
        
        EXPECT_EQ(result, expected) << "Failed at difference position " << diff_pos;
        EXPECT_EQ(result, diff_pos);
    }
}

TEST_F(ZlibCompare256Test, AllZeros) {
    std::vector<uint8_t> buf0(256, 0x00);
    std::vector<uint8_t> buf1(256, 0x00);
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, 256u);
}

TEST_F(ZlibCompare256Test, AllOnes) {
    std::vector<uint8_t> buf0(256, 0xFF);
    std::vector<uint8_t> buf1(256, 0xFF);
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, 256u);
}

TEST_F(ZlibCompare256Test, RandomPattern) {
    std::vector<uint8_t> buf0(256);
    std::vector<uint8_t> buf1(256);
    
    for (size_t i = 0; i < 256; i++) {
        buf0[i] = buf1[i] = static_cast<uint8_t>((i * 1103515245 + 12345) & 0xFF);
    }
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, 256u);
}

TEST_F(ZlibCompare256Test, AlternatingPattern) {
    std::vector<uint8_t> buf0(256);
    std::vector<uint8_t> buf1(256);
    
    for (size_t i = 0; i < 256; i++) {
        buf0[i] = buf1[i] = (i & 1) ? 0xAA : 0x55;
    }
    
    uint32_t result = zlib_compare256(buf0.data(), buf1.data());
    
    EXPECT_EQ(result, 256u);
}
