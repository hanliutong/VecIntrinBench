#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_s32f_multiply_32f(float* cVector, const float* aVector, const float scalar, unsigned int num_points);

inline std::vector<float> RandomData(int n) {
    std::vector<float> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = (float)rand() / RAND_MAX * 20.0f - 10.0f;
    }
    return data;
}

std::vector<float> ScalarMultiplyReference(const std::vector<float>& a, float scalar) {
    std::vector<float> result(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        result[i] = a[i] * scalar;
    }
    return result;
}

void TestScalarMultiply(int num_points, float scalar) {
    auto a = RandomData(num_points);
    std::vector<float> result(num_points);
    std::vector<float> expected = ScalarMultiplyReference(a, scalar);
    
    volk_32f_s32f_multiply_32f(result.data(), a.data(), scalar, num_points);
    
    for (int i = 0; i < num_points; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-5);
    }
}

TEST(Volk32fS32fMultiply32f, Size1) {
    TestScalarMultiply(1, 3.14f);
}

TEST(Volk32fS32fMultiply32f, Size7) {
    TestScalarMultiply(7, 2.5f);
}

TEST(Volk32fS32fMultiply32f, Size64) {
    TestScalarMultiply(64, -1.5f);
}

TEST(Volk32fS32fMultiply32f, Size1000) {
    TestScalarMultiply(1000, 0.5f);
}
