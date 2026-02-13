#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_16u_x2_add_saturated_16u(uint16_t* outVector,
                                           const uint16_t* inVectorA,
                                           const uint16_t* inVectorB,
                                           unsigned int num_points);

TEST(Volk16uX2AddSaturated16u, Size1)
{
    std::vector<uint16_t> a(1), b(1), result(1);
    a[0] = 60000;
    b[0] = 10000;
    volk_16u_x2_add_saturated_16u(result.data(), a.data(), b.data(), 1);
    EXPECT_EQ(result[0], 65535);
}

TEST(Volk16uX2AddSaturated16u, Size7)
{
    std::vector<uint16_t> a(7), b(7), result(7);
    for (int i = 0; i < 7; i++) {
        a[i] = 1000 * i;
        b[i] = 500 * i;
    }
    volk_16u_x2_add_saturated_16u(result.data(), a.data(), b.data(), 7);
    for (int i = 0; i < 7; i++) {
        uint32_t expected = (uint32_t)a[i] + (uint32_t)b[i];
        if (expected > 65535)
            expected = 65535;
        EXPECT_EQ(result[i], (uint16_t)expected);
    }
}

TEST(Volk16uX2AddSaturated16u, Size64)
{
    std::vector<uint16_t> a(64), b(64), result(64);
    for (int i = 0; i < 64; i++) {
        a[i] = 50000 + (i % 20) * 100;
        b[i] = 10000 + (i % 15) * 200;
    }
    volk_16u_x2_add_saturated_16u(result.data(), a.data(), b.data(), 64);
    for (int i = 0; i < 64; i++) {
        uint32_t expected = (uint32_t)a[i] + (uint32_t)b[i];
        if (expected > 65535)
            expected = 65535;
        EXPECT_EQ(result[i], (uint16_t)expected);
    }
}

TEST(Volk16uX2AddSaturated16u, Size1000)
{
    std::vector<uint16_t> a(1000), b(1000), result(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = (i % 100) * 500;
        b[i] = (i % 80) * 600;
    }
    volk_16u_x2_add_saturated_16u(result.data(), a.data(), b.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        uint32_t expected = (uint32_t)a[i] + (uint32_t)b[i];
        if (expected > 65535)
            expected = 65535;
        EXPECT_EQ(result[i], (uint16_t)expected);
    }
}
