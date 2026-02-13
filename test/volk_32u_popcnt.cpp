#include <gtest/gtest.h>
#include <cstdint>

extern void volk_32u_popcnt(uint32_t* ret, const uint32_t value);

TEST(V32uPopcnt, TestValue1) {
    uint32_t result = 0;
    volk_32u_popcnt(&result, 0x55555555);
    EXPECT_EQ(result, 16u);
}

TEST(V32uPopcnt, TestValue2) {
    uint32_t result = 0;
    volk_32u_popcnt(&result, 0xFFFFFFFF);
    EXPECT_EQ(result, 32u);
}

TEST(V32uPopcnt, TestValue3) {
    uint32_t result = 0;
    volk_32u_popcnt(&result, 0x00000000);
    EXPECT_EQ(result, 0u);
}

TEST(V32uPopcnt, TestValue4) {
    uint32_t result = 0;
    volk_32u_popcnt(&result, 0x0000000F);
    EXPECT_EQ(result, 4u);
}
