#include <gtest/gtest.h>
#include <vector>
#include <cmath>

extern void volk_64f_x2_add_64f(double* cVector, const double* aVector, const double* bVector, unsigned int num_points);

TEST(V64fX2Add64f, Size1) {
    double a[1] = {1.5};
    double b[1] = {2.5};
    double c[1];
    volk_64f_x2_add_64f(c, a, b, 1);
    EXPECT_NEAR(c[0], 4.0, 1e-10);
}

TEST(V64fX2Add64f, Size7) {
    std::vector<double> a(7), b(7), c(7);
    for (int i = 0; i < 7; i++) {
        a[i] = (double)i;
        b[i] = (double)(i + 1);
    }
    volk_64f_x2_add_64f(c.data(), a.data(), b.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_TRUE(std::isfinite(c[i]));
    }
}

TEST(V64fX2Add64f, Size64) {
    std::vector<double> a(64), b(64), c(64);
    for (int i = 0; i < 64; i++) {
        a[i] = (double)(i % 10) * 0.1;
        b[i] = (double)(i % 5) * 0.2;
    }
    volk_64f_x2_add_64f(c.data(), a.data(), b.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_TRUE(std::isfinite(c[i]));
    }
}

TEST(V64fX2Add64f, Size1000) {
    std::vector<double> a(1000), b(1000), c(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = (double)i * 0.01;
        b[i] = (double)i * 0.02;
    }
    volk_64f_x2_add_64f(c.data(), a.data(), b.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_TRUE(std::isfinite(c[i]));
    }
}
