#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_s32f_add_32f(float* cVector, const float* aVector, const float scalar, unsigned int num_points);

inline std::vector<float> RandomData(int n) {
    std::vector<float> data(n);
    for (int i = 0; i < n; i++) {
        data[i] = (float)rand() / RAND_MAX * 200.0f - 100.0f;
    }
    return data;
}

std::vector<float> ScalarAddReference(const std::vector<float>& a, float scalar) {
    std::vector<float> result(a.size());
    for (size_t i = 0; i < a.size(); i++) {
        result[i] = a[i] + scalar;
    }
    return result;
}

void TestScalarAdd(int num_points, float scalar) {
    auto a = RandomData(num_points);
    std::vector<float> result(num_points);
    std::vector<float> expected = ScalarAddReference(a, scalar);
    
    volk_32f_s32f_add_32f(result.data(), a.data(), scalar, num_points);
    
    for (int i = 0; i < num_points; i++) {
        EXPECT_NEAR(result[i], expected[i], 1e-5);
    }
}

TEST(Volk32fS32fAdd32f, Size1) {
    TestScalarAdd(1, 10.0f);
}

TEST(Volk32fS32fAdd32f, Size7) {
    TestScalarAdd(7, -5.5f);
}

TEST(Volk32fS32fAdd32f, Size64) {
    TestScalarAdd(64, 3.14f);
}

TEST(Volk32fS32fAdd32f, Size1000) {
    TestScalarAdd(1000, -2.7f);
}
