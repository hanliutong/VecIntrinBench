#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include <cstring>

extern uint32_t zlib_adler32(uint32_t adler, const uint8_t *buf, size_t len);

class ZlibAdler32Test : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
    
    uint32_t reference_adler32(uint32_t adler, const uint8_t *buf, size_t len) {
        const uint32_t BASE = 65521U;
        const size_t NMAX = 5552;
        uint32_t sum2 = (adler >> 16) & 0xffff;
        adler &= 0xffff;
        
        while (len >= NMAX) {
            for (size_t i = 0; i < NMAX; i++) {
                adler += buf[i];
                sum2 += adler;
            }
            adler %= BASE;
            sum2 %= BASE;
            buf += NMAX;
            len -= NMAX;
        }
        
        for (size_t i = 0; i < len; i++) {
            adler += buf[i];
            sum2 += adler;
        }
        adler %= BASE;
        sum2 %= BASE;
        return adler | (sum2 << 16);
    }
};

TEST_F(ZlibAdler32Test, EmptyBuffer) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf;
    
    uint32_t result = zlib_adler32(initial, buf.data(), 0);
    uint32_t expected = reference_adler32(initial, buf.data(), 0);
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, SingleByte) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf = {0x42};
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, SmallBuffer) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf = {0x01, 0x02, 0x03, 0x04, 0x05};
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, MediumBuffer) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf(256);
    for (size_t i = 0; i < buf.size(); i++) {
        buf[i] = static_cast<uint8_t>(i);
    }
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, LargeBuffer) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf(10000);
    for (size_t i = 0; i < buf.size(); i++) {
        buf[i] = static_cast<uint8_t>(i * 7 + 13);
    }
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, AllZeros) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf(1024, 0);
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, AllOnes) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf(1024, 0xFF);
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, RandomData) {
    uint32_t initial = 1;
    std::vector<uint8_t> buf(5000);
    for (size_t i = 0; i < buf.size(); i++) {
        buf[i] = static_cast<uint8_t>((i * 1103515245 + 12345) & 0xFF);
    }
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, NonInitialAdler) {
    uint32_t initial = 0x12345678;
    std::vector<uint8_t> buf(512);
    for (size_t i = 0; i < buf.size(); i++) {
        buf[i] = static_cast<uint8_t>(i);
    }
    
    uint32_t result = zlib_adler32(initial, buf.data(), buf.size());
    uint32_t expected = reference_adler32(initial, buf.data(), buf.size());
    
    EXPECT_EQ(result, expected);
}

TEST_F(ZlibAdler32Test, AlignmentTest) {
    std::vector<uint8_t> buf(1024);
    for (size_t i = 0; i < buf.size(); i++) {
        buf[i] = static_cast<uint8_t>(i);
    }
    
    for (size_t offset = 0; offset < 32 && offset < buf.size(); offset++) {
        uint32_t result = zlib_adler32(1, buf.data() + offset, buf.size() - offset);
        uint32_t expected = reference_adler32(1, buf.data() + offset, buf.size() - offset);
        EXPECT_EQ(result, expected) << "Failed at offset " << offset;
    }
}
