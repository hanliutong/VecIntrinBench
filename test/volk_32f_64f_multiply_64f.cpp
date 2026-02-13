#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_64f_multiply_64f(double* cVector, const float* aVector, const double* bVector, unsigned int num_points);

TEST(Volk32f64fMultiply64f, Size1) {
    std::vector<float> a(1);
    std::vector<double> b(1);
    std::vector<double> result(1);
    
    a[0] = 2.0f;
    b[0] = 3.0;
    
    volk_32f_64f_multiply_64f(result.data(), a.data(), b.data(), 1);
    
    EXPECT_DOUBLE_EQ(result[0], 6.0);
}

TEST(Volk32f64fMultiply64f, Size7) {
    std::vector<float> a(7);
    std::vector<double> b(7);
    std::vector<double> result(7);
    
    for (int i = 0; i < 7; i++) {
        a[i] = static_cast<float>(i + 1) * 0.5f;
        b[i] = static_cast<double>(i + 1) * 0.3;
    }
    
    volk_32f_64f_multiply_64f(result.data(), a.data(), b.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        double expected = static_cast<double>(a[i]) * b[i];
        EXPECT_NEAR(result[i], expected, 1e-10);
    }
}

TEST(Volk32f64fMultiply64f, Size64) {
    std::vector<float> a(64);
    std::vector<double> b(64);
    std::vector<double> result(64);
    
    for (int i = 0; i < 64; i++) {
        a[i] = static_cast<float>(i) * 0.1f;
        b[i] = static_cast<double>(i) * 0.2;
    }
    
    volk_32f_64f_multiply_64f(result.data(), a.data(), b.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        double expected = static_cast<double>(a[i]) * b[i];
        EXPECT_NEAR(result[i], expected, 1e-10);
    }
}

TEST(Volk32f64fMultiply64f, Size1000) {
    std::vector<float> a(1000);
    std::vector<double> b(1000);
    std::vector<double> result(1000);
    
    for (int i = 0; i < 1000; i++) {
        a[i] = static_cast<float>(i % 100) * 0.01f;
        b[i] = static_cast<double>(i % 100) * 0.02;
    }
    
    volk_32f_64f_multiply_64f(result.data(), a.data(), b.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        double expected = static_cast<double>(a[i]) * b[i];
        EXPECT_NEAR(result[i], expected, 1e-10);
    }
}
