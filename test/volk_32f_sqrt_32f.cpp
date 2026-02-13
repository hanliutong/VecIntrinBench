#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_sqrt_32f(float* cVector, const float* aVector, unsigned int num_points);

inline std::vector<float> RandomData(int n) {
    std::vector<float> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = (float)rand() / RAND_MAX * 100.0f;  // Positive values for sqrt
    }
    return data;
}

std::vector<float> SqrtReference(const std::vector<float>& a) {
    std::vector<float> result(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        result[i] = sqrtf(a[i]);
    }
    return result;
}

void TestSqrt(int num_points) {
    auto a = RandomData(num_points);
    std::vector<float> result(num_points);
    std::vector<float> expected = SqrtReference(a);
    
    volk_32f_sqrt_32f(result.data(), a.data(), num_points);
    
    for (int i = 0; i < num_points; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-5);
    }
}

TEST(Volk32fSqrt32f, Size1) {
    TestSqrt(1);
}

TEST(Volk32fSqrt32f, Size7) {
    TestSqrt(7);
}

TEST(Volk32fSqrt32f, Size64) {
    TestSqrt(64);
}

TEST(Volk32fSqrt32f, Size1000) {
    TestSqrt(1000);
}
