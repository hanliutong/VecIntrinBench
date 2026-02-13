#include <gtest/gtest.h>
#include <vector>
#include <cmath>

void volk_32f_x2_pow_32f(float* cVector, const float* bVector, const float* aVector, unsigned int num_points);

TEST(Volk32fX2Pow32f, Size1) {
    std::vector<float> a = {2.0f};
    std::vector<float> b = {3.0f};
    std::vector<float> output(1);
    
    volk_32f_x2_pow_32f(output.data(), b.data(), a.data(), 1);
    EXPECT_NEAR(output[0], 8.0f, 1e-2);
}

TEST(Volk32fX2Pow32f, Size64) {
    std::vector<float> a(64);
    std::vector<float> b(64);
    std::vector<float> output(64);
    std::vector<float> expected(64);
    
    for (int i = 0; i < 64; i++) {
        a[i] = 2.0f + static_cast<float>(i % 10) * 0.1f;
        b[i] = 2.0f;
        expected[i] = powf(a[i], b[i]);
    }
    
    volk_32f_x2_pow_32f(output.data(), b.data(), a.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-2);
    }
}

TEST(Volk32fX2Pow32f, Size1000) {
    std::vector<float> a(1000);
    std::vector<float> b(1000);
    std::vector<float> output(1000);
    std::vector<float> expected(1000);
    
    for (int i = 0; i < 1000; i++) {
        a[i] = 1.5f + static_cast<float>(i % 20) * 0.05f;
        b[i] = 2.0f;
        expected[i] = powf(a[i], b[i]);
    }
    
    volk_32f_x2_pow_32f(output.data(), b.data(), a.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(output[i], expected[i], 1e-2);
    }
}
