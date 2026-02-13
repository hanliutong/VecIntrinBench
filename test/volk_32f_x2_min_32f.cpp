#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <algorithm>

extern void volk_32f_x2_min_32f(float* cVector, const float* aVector, const float* bVector, unsigned int num_points);

inline std::vector<float> RandomData(int n) {
    std::vector<float> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = (float)rand() / RAND_MAX * 200.0f - 100.0f;
    }
    return data;
}

std::vector<float> MinReference(const std::vector<float>& a, const std::vector<float>& b) {
    std::vector<float> result(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        result[i] = std::min(a[i], b[i]);
    }
    return result;
}

void TestMin(int num_points) {
    auto a = RandomData(num_points);
    auto b = RandomData(num_points);
    std::vector<float> result(num_points);
    std::vector<float> expected = MinReference(a, b);
    
    volk_32f_x2_min_32f(result.data(), a.data(), b.data(), num_points);
    
    for (int i = 0; i < num_points; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-6);
    }
}

TEST(Volk32fX2Min32f, Size1) {
    TestMin(1);
}

TEST(Volk32fX2Min32f, Size7) {
    TestMin(7);
}

TEST(Volk32fX2Min32f, Size64) {
    TestMin(64);
}

TEST(Volk32fX2Min32f, Size1000) {
    TestMin(1000);
}
