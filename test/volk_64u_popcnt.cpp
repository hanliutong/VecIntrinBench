#include <gtest/gtest.h>
#include <cstdint>

extern void volk_64u_popcnt(uint64_t* ret, const uint64_t value);

TEST(V64uPopcnt, TestValue1) {
    uint64_t result = 0;
    volk_64u_popcnt(&result, 0x5555555555555555ULL);
    EXPECT_EQ(result, 32u);
}

TEST(V64uPopcnt, TestValue2) {
    uint64_t result = 0;
    volk_64u_popcnt(&result, 0xFFFFFFFFFFFFFFFFULL);
    EXPECT_EQ(result, 64u);
}

TEST(V64uPopcnt, TestValue3) {
    uint64_t result = 0;
    volk_64u_popcnt(&result, 0x0000000000000000ULL);
    EXPECT_EQ(result, 0u);
}

TEST(V64uPopcnt, TestValue4) {
    uint64_t result = 0;
    volk_64u_popcnt(&result, 0x00000000000000FFULL);
    EXPECT_EQ(result, 8u);
}
