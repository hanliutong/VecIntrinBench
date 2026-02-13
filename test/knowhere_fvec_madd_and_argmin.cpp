#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include <limits>

extern int fvec_madd_and_argmin(size_t n, const float* a, float bf, const float* b, float* c);

TEST(KnowhereMADDArgminTest, SmallSize) {
    std::vector<float> a = {5.0f, 2.0f, 8.0f, 1.0f};
    std::vector<float> b = {1.0f, 3.0f, 2.0f, 4.0f};
    std::vector<float> c(4);
    float bf = 2.0f;
    size_t n = 4;
    
    int min_idx = fvec_madd_and_argmin(n, a.data(), bf, b.data(), c.data());
    
    float min_val = std::numeric_limits<float>::max();
    int expected_idx = -1;
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
        if (c[i] < min_val) {
            min_val = c[i];
            expected_idx = i;
        }
    }
    
    EXPECT_EQ(min_idx, expected_idx);
}

TEST(KnowhereMADDArgminTest, Size8) {
    size_t n = 8;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 0.5f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(n - i);
        b[i] = static_cast<float>(i + 2);
    }
    
    int min_idx = fvec_madd_and_argmin(n, a.data(), bf, b.data(), c.data());
    
    float min_val = std::numeric_limits<float>::max();
    int expected_idx = -1;
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
        if (c[i] < min_val) {
            min_val = c[i];
            expected_idx = i;
        }
    }
    
    EXPECT_EQ(min_idx, expected_idx);
}

TEST(KnowhereMADDArgminTest, Size16) {
    size_t n = 16;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 1.5f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i + 1) * 0.5f;
        b[i] = static_cast<float>(n - i) * 0.3f;
    }
    
    int min_idx = fvec_madd_and_argmin(n, a.data(), bf, b.data(), c.data());
    
    float min_val = std::numeric_limits<float>::max();
    int expected_idx = -1;
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
        if (c[i] < min_val) {
            min_val = c[i];
            expected_idx = i;
        }
    }
    
    EXPECT_EQ(min_idx, expected_idx);
}

TEST(KnowhereMADDArgminTest, LargeSize) {
    size_t n = 128;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 3.0f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i % 10) / 10.0f;
        b[i] = static_cast<float>((n - i) % 7) / 7.0f;
    }
    
    int min_idx = fvec_madd_and_argmin(n, a.data(), bf, b.data(), c.data());
    
    float min_val = std::numeric_limits<float>::max();
    int expected_idx = -1;
    for (size_t i = 0; i < n; i++) {
        float expected = a[i] + bf * b[i];
        EXPECT_NEAR(c[i], expected, 1e-5 * std::abs(expected));
        if (c[i] < min_val) {
            min_val = c[i];
            expected_idx = i;
        }
    }
    
    EXPECT_EQ(min_idx, expected_idx);
}

TEST(KnowhereMADDArgminTest, MinAtFirst) {
    size_t n = 10;
    std::vector<float> a(n);
    std::vector<float> b(n);
    std::vector<float> c(n);
    float bf = 1.0f;
    
    for (size_t i = 0; i < n; i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = static_cast<float>(i + 1);
    }
    
    a[0] = 0.0f;
    b[0] = 0.0f;
    
    int min_idx = fvec_madd_and_argmin(n, a.data(), bf, b.data(), c.data());
    
    EXPECT_EQ(min_idx, 0);
}
