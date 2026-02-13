#include <gtest/gtest.h>
#include <vector>
#include <complex>
#include <cmath>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_32f_dot_prod_32fc(lv_32fc_t* result,
                                         const lv_32fc_t* input,
                                         const float* taps,
                                         unsigned int num_points);

static void reference_volk_32fc_32f_dot_prod_32fc(lv_32fc_t* result,
                                                    const lv_32fc_t* input,
                                                    const float* taps,
                                                    unsigned int num_points)
{
    lv_32fc_t sum(0.0f, 0.0f);
    for (unsigned int i = 0; i < num_points; i++) {
        sum += input[i] * taps[i];
    }
    *result = sum;
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    std::vector<float> taps(n);
    lv_32fc_t result;
    lv_32fc_t ref;

    for (int i = 0; i < n; i++) {
        input[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
        taps[i] = i * 0.3f + 0.5f;
    }

    reference_volk_32fc_32f_dot_prod_32fc(&ref, input.data(), taps.data(), n);
    volk_32fc_32f_dot_prod_32fc(&result, input.data(), taps.data(), n);

    // Tolerance scaled for accumulated float errors (Neon vectorization reordering)
    float tol = std::max(1e-4f, 1e-4f * std::abs(ref.real()));
    EXPECT_NEAR(result.real(), ref.real(), tol);
    tol = std::max(1e-4f, 1e-4f * std::abs(ref.imag()));
    EXPECT_NEAR(result.imag(), ref.imag(), tol);
}

TEST(volk_32fc_32f_dot_prod_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_32f_dot_prod_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_32f_dot_prod_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_32f_dot_prod_32fc_test, Size1000) { test_case(1000); }
