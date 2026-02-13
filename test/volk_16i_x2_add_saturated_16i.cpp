#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <inttypes.h>
extern void volk_16i_x2_add_saturated_16i(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points);

static void reference(int16_t* outVector, const int16_t* inVectorA, const int16_t* inVectorB, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        int32_t sum = (int32_t)inVectorA[i] + (int32_t)inVectorB[i];
        if (sum > 32767)
            sum = 32767;
        else if (sum < -32768)
            sum = -32768;
        outVector[i] = (int16_t)sum;
    }
}

static void test_case(int n) {
    std::vector<int16_t> a(n), b(n), expected(n), actual(n);
    
    for (int i = 0; i < n; i++) {
        a[i] = (rand() % 65536) - 32768;
        b[i] = (rand() % 65536) - 32768;
    }
    
    reference(expected.data(), a.data(), b.data(), n);
    volk_16i_x2_add_saturated_16i(actual.data(), a.data(), b.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(expected[i], actual[i]) << "Mismatch at index " << i;
    }
}

TEST(V16iX2AddSaturated16i, Size1) { test_case(1); }
TEST(V16iX2AddSaturated16i, Size7) { test_case(7); }
TEST(V16iX2AddSaturated16i, Size64) { test_case(64); }
TEST(V16iX2AddSaturated16i, Size1000) { test_case(1000); }

TEST(V16iX2AddSaturated16i, Saturation) {
    std::vector<int16_t> a = {30000, -30000, 32767, -32768};
    std::vector<int16_t> b = {10000, -10000, 100, -100};
    std::vector<int16_t> expected = {32767, -32768, 32767, -32768};
    std::vector<int16_t> actual(4);
    
    volk_16i_x2_add_saturated_16i(actual.data(), a.data(), b.data(), 4);
    
    for (size_t i = 0; i < 4; i++) {
        EXPECT_EQ(expected[i], actual[i]);
    }
}
