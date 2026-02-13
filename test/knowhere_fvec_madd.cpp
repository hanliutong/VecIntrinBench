#include <gtest/gtest.h>
#include <cmath>
#include <vector>

extern void fvec_madd(size_t n, const float* a, float bf, const float* b, float* c);

TEST(KnowhereMADDTest, SmallSize) {
    std::vector<float> a = {1.0f, 2.0f, 3.0f, 4.0f};
    std::vector<float> b = {2.0f, 3.0f, 4.0f, 5.0f};
    std::vector<float> c(4);
    float bf = 2.0f;
    size_t n = 4;
    
    fvec_madd(n, a.data(), bf, b.data(), c.data());
    
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
    }
}

TEST(KnowhereMADDTest, Size8) {
    size_t n = 8;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 0.5f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = static_cast<float>(i + 2);
    }
    
    fvec_madd(n, a.data(), bf, b.data(), c.data());
    
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
    }
}

TEST(KnowhereMADDTest, Size16) {
    size_t n = 16;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 1.5f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i + 1) * 0.5f;
        b[i] = static_cast<float>(i + 1) * 1.5f;
    }
    
    fvec_madd(n, a.data(), bf, b.data(), c.data());
    
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
    }
}

TEST(KnowhereMADDTest, LargeSize) {
    size_t n = 128;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 3.0f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i % 10) / 10.0f;
        b[i] = static_cast<float>((i + 3) % 7) / 7.0f;
    }
    
    fvec_madd(n, a.data(), bf, b.data(), c.data());
    
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
    }
}

TEST(KnowhereMADDTest, ZeroScalar) {
    size_t n = 16;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 0.0f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = static_cast<float>(i + 2);
    }
    
    fvec_madd(n, a.data(), bf, b.data(), c.data());
    
    for (size_t i = 0; i < n; i++) {
        EXPECT_FLOAT_EQ(c[i], a[i]);
    }
}
