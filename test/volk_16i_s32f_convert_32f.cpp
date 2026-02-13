#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <inttypes.h>
extern void volk_16i_s32f_convert_32f(float* outputVector, const int16_t* inputVector, const float scalar, unsigned int num_points);

static void reference(float* outputVector, const int16_t* inputVector, const float scalar, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        outputVector[i] = ((float)inputVector[i]) / scalar;
    }
}

static void test_case(int n) {
    std::vector<int16_t> input(n);
    std::vector<float> expected(n), actual(n);
    float scalar = 100.0f;
    
    for (int i = 0; i < n; i++) {
        input[i] = (rand() % 2000) - 1000;
    }
    
    reference(expected.data(), input.data(), scalar, n);
    volk_16i_s32f_convert_32f(actual.data(), input.data(), scalar, n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(expected[i], actual[i], 1e-5f) << "Mismatch at index " << i;
    }
}

TEST(V16iS32fConvert32f, Size1) { test_case(1); }
TEST(V16iS32fConvert32f, Size7) { test_case(7); }
TEST(V16iS32fConvert32f, Size64) { test_case(64); }
TEST(V16iS32fConvert32f, Size1000) { test_case(1000); }
