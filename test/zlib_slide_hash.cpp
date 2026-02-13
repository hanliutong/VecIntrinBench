#include <gtest/gtest.h>
#include <cstdint>
#include <vector>

extern void zlib_slide_hash(uint16_t *table, uint32_t entries, uint16_t wsize);

class ZlibSlideHashTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
    
    void reference_slide_hash(uint16_t *table, uint32_t entries, uint16_t wsize) {
        for (uint32_t i = 0; i < entries; i++) {
            uint16_t m = table[i];
            table[i] = (m >= wsize) ? (m - wsize) : 0;
        }
    }
};

TEST_F(ZlibSlideHashTest, SmallTable) {
    const uint32_t entries = 16;
    const uint16_t wsize = 100;
    
    std::vector<uint16_t> table(entries);
    std::vector<uint16_t> expected(entries);
    
    for (uint32_t i = 0; i < entries; i++) {
        table[i] = expected[i] = static_cast<uint16_t>(i * 50);
    }
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]) << "Failed at index " << i;
    }
}

TEST_F(ZlibSlideHashTest, LargeTable) {
    const uint32_t entries = 1024;
    const uint16_t wsize = 256;
    
    std::vector<uint16_t> table(entries);
    std::vector<uint16_t> expected(entries);
    
    for (uint32_t i = 0; i < entries; i++) {
        table[i] = expected[i] = static_cast<uint16_t>((i * 37 + 17) % 65536);
    }
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]) << "Failed at index " << i;
    }
}

TEST_F(ZlibSlideHashTest, AllZeros) {
    const uint32_t entries = 128;
    const uint16_t wsize = 100;
    
    std::vector<uint16_t> table(entries, 0);
    std::vector<uint16_t> expected(entries, 0);
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]);
        EXPECT_EQ(table[i], 0);
    }
}

TEST_F(ZlibSlideHashTest, AllBelowWsize) {
    const uint32_t entries = 64;
    const uint16_t wsize = 1000;
    
    std::vector<uint16_t> table(entries);
    std::vector<uint16_t> expected(entries);
    
    for (uint32_t i = 0; i < entries; i++) {
        table[i] = expected[i] = static_cast<uint16_t>(i * 5);
    }
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]);
        EXPECT_EQ(table[i], 0);
    }
}

TEST_F(ZlibSlideHashTest, AllAboveWsize) {
    const uint32_t entries = 256;
    const uint16_t wsize = 100;
    
    std::vector<uint16_t> table(entries);
    std::vector<uint16_t> expected(entries);
    
    for (uint32_t i = 0; i < entries; i++) {
        table[i] = expected[i] = static_cast<uint16_t>(200 + i);
    }
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]) << "Failed at index " << i;
    }
}

TEST_F(ZlibSlideHashTest, MixedValues) {
    const uint32_t entries = 512;
    const uint16_t wsize = 300;
    
    std::vector<uint16_t> table(entries);
    std::vector<uint16_t> expected(entries);
    
    for (uint32_t i = 0; i < entries; i++) {
        uint16_t val = static_cast<uint16_t>((i * 127 + 53) % 65536);
        table[i] = expected[i] = val;
    }
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]) << "Failed at index " << i;
    }
}

TEST_F(ZlibSlideHashTest, MaxValues) {
    const uint32_t entries = 128;
    const uint16_t wsize = 1000;
    
    std::vector<uint16_t> table(entries, 0xFFFF);
    std::vector<uint16_t> expected(entries, 0xFFFF);
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]);
    }
}

TEST_F(ZlibSlideHashTest, ExactWsize) {
    const uint32_t entries = 64;
    const uint16_t wsize = 500;
    
    std::vector<uint16_t> table(entries, wsize);
    std::vector<uint16_t> expected(entries, wsize);
    
    zlib_slide_hash(table.data(), entries, wsize);
    reference_slide_hash(expected.data(), entries, wsize);
    
    for (uint32_t i = 0; i < entries; i++) {
        EXPECT_EQ(table[i], expected[i]);
        EXPECT_EQ(table[i], 0);
    }
}

TEST_F(ZlibSlideHashTest, VariousSizes) {
    const std::vector<uint32_t> sizes = {1, 7, 8, 15, 16, 31, 32, 63, 64, 127, 128, 255, 256};
    const uint16_t wsize = 200;
    
    for (uint32_t entries : sizes) {
        std::vector<uint16_t> table(entries);
        std::vector<uint16_t> expected(entries);
        
        for (uint32_t i = 0; i < entries; i++) {
            table[i] = expected[i] = static_cast<uint16_t>(i * 13 + 100);
        }
        
        zlib_slide_hash(table.data(), entries, wsize);
        reference_slide_hash(expected.data(), entries, wsize);
        
        for (uint32_t i = 0; i < entries; i++) {
            EXPECT_EQ(table[i], expected[i]) << "Failed at size " << entries << ", index " << i;
        }
    }
}
