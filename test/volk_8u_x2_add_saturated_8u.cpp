#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
extern void volk_8u_x2_add_saturated_8u(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points);

static void reference(uint8_t* outVector, const uint8_t* inVectorA, const uint8_t* inVectorB, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        uint16_t sum = (uint16_t)inVectorA[i] + (uint16_t)inVectorB[i];
        if (sum > 255)
            sum = 255;
        outVector[i] = (uint8_t)sum;
    }
}

static void test_case(int n) {
    std::vector<uint8_t> a(n), b(n), expected(n), actual(n);
    
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 256;
        b[i] = rand() % 256;
    }
    
    reference(expected.data(), a.data(), b.data(), n);
    volk_8u_x2_add_saturated_8u(actual.data(), a.data(), b.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(expected[i], actual[i]) << "Mismatch at index " << i;
    }
}

TEST(V8uX2AddSaturated8u, Size1) { test_case(1); }
TEST(V8uX2AddSaturated8u, Size7) { test_case(7); }
TEST(V8uX2AddSaturated8u, Size64) { test_case(64); }
TEST(V8uX2AddSaturated8u, Size1000) { test_case(1000); }

TEST(V8uX2AddSaturated8u, Saturation) {
    std::vector<uint8_t> a = {200, 100, 255, 0};
    std::vector<uint8_t> b = {100, 50, 10, 255};
    std::vector<uint8_t> expected = {255, 150, 255, 255};
    std::vector<uint8_t> actual(4);
    
    volk_8u_x2_add_saturated_8u(actual.data(), a.data(), b.data(), 4);
    
    for (size_t i = 0; i < 4; i++) {
        EXPECT_EQ(expected[i], actual[i]);
    }
}
