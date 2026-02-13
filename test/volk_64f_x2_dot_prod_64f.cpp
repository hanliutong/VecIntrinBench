#include <gtest/gtest.h>
#include <vector>
#include <cmath>

extern void volk_64f_x2_dot_prod_64f(double* result, const double* input, const double* taps, unsigned int num_points);

TEST(V64fX2DotProd64f, Size1) {
    double a[1] = {3.0};
    double b[1] = {4.0};
    double result;
    volk_64f_x2_dot_prod_64f(&result, a, b, 1);
    EXPECT_NEAR(result, 12.0, 1e-10);
}

TEST(V64fX2DotProd64f, Size7) {
    std::vector<double> a(7), b(7);
    for (int i = 0; i < 7; i++) {
        a[i] = (double)i;
        b[i] = 1.0;
    }
    double result;
    volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 7);
    EXPECT_TRUE(std::isfinite(result));
}

TEST(V64fX2DotProd64f, Size64) {
    std::vector<double> a(64), b(64);
    for (int i = 0; i < 64; i++) {
        a[i] = (double)(i % 10) * 0.1;
        b[i] = 1.0;
    }
    double result;
    volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 64);
    EXPECT_TRUE(std::isfinite(result));
}

TEST(V64fX2DotProd64f, Size1000) {
    std::vector<double> a(1000), b(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = (double)i * 0.01;
        b[i] = 0.5;
    }
    double result;
    volk_64f_x2_dot_prod_64f(&result, a.data(), b.data(), 1000);
    EXPECT_TRUE(std::isfinite(result));
}
