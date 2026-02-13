#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include <algorithm>

void volk_32f_tan_32f(float* bVector, const float* aVector, unsigned int num_points);

// Helper function to check tan accuracy with combined absolute and relative tolerance
static void EXPECT_TAN_NEAR(float actual, float expected, float abs_tol = 1e-4, float rel_tol = 1e-5) {
    float abs_diff = std::abs(actual - expected);
    float threshold = std::max(abs_tol, std::abs(expected) * rel_tol);
    
    // Debug: print all mismatches
    if (abs_diff > threshold) {
        printf("MISMATCH: actual=%f, expected=%f, diff=%f, threshold=%f\n",
               actual, expected, abs_diff, threshold);
    }
    
    EXPECT_LE(abs_diff, threshold)
        << "actual=" << actual << ", expected=" << expected
        << ", abs_diff=" << abs_diff << ", threshold=" << threshold;
}

TEST(Volk32fTan32f, Size1) {
    std::vector<float> input = {0.0f};
    std::vector<float> output(1);
    
    volk_32f_tan_32f(output.data(), input.data(), 1);
    EXPECT_NEAR(output[0], 0.0f, 1e-5);
}

TEST(Volk32fTan32f, Size7) {
    std::vector<float> input = {0.0f, M_PI/6, M_PI/4, M_PI/3, -M_PI/6, -M_PI/4, -M_PI/3};
    std::vector<float> output(7);
    
    volk_32f_tan_32f(output.data(), input.data(), 7);
    
    EXPECT_NEAR(output[0], 0.0f, 1e-5);
    EXPECT_NEAR(output[1], 0.577350f, 1e-5);
    EXPECT_NEAR(output[2], 1.0f, 1e-5);
    EXPECT_NEAR(output[3], 1.732051f, 1e-5);
    EXPECT_NEAR(output[4], -0.577350f, 1e-5);
    EXPECT_NEAR(output[5], -1.0f, 1e-5);
    EXPECT_NEAR(output[6], -1.732051f, 1e-5);
}

TEST(Volk32fTan32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i) * M_PI / 128;
    }
    
    volk_32f_tan_32f(output.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_TAN_NEAR(output[i], tanf(input[i]));
    }
}

TEST(Volk32fTan32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i - 500) * M_PI / 2000;
    }
    
    volk_32f_tan_32f(output.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_TAN_NEAR(output[i], tanf(input[i]));
    }
}
