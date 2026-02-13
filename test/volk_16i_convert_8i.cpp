#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <inttypes.h>
extern void volk_16i_convert_8i(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points);

static void reference(int8_t* outputVector, const int16_t* inputVector, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        outputVector[i] = (int8_t)(inputVector[i] >> 8);
    }
}

static void test_case(int n) {
    std::vector<int16_t> input(n);
    std::vector<int8_t> expected(n), actual(n);
    
    for (int i = 0; i < n; i++) {
        input[i] = (rand() % 65536) - 32768;
    }
    
    reference(expected.data(), input.data(), n);
    volk_16i_convert_8i(actual.data(), input.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(expected[i], actual[i]) << "Mismatch at index " << i;
    }
}

TEST(V16iConvert8i, Size1) { test_case(1); }
TEST(V16iConvert8i, Size7) { test_case(7); }
TEST(V16iConvert8i, Size64) { test_case(64); }
TEST(V16iConvert8i, Size1000) { test_case(1000); }
