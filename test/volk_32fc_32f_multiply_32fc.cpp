#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_32f_multiply_32fc(lv_32fc_t* cVector,
                                         const lv_32fc_t* aVector,
                                         const float* bVector,
                                         unsigned int num_points);

static void reference_volk_32fc_32f_multiply_32fc(lv_32fc_t* cVector,
                                                    const lv_32fc_t* aVector,
                                                    const float* bVector,
                                                    unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        cVector[i] = aVector[i] * bVector[i];
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> a(n);
    std::vector<float> b(n);
    std::vector<lv_32fc_t> result(n);
    std::vector<lv_32fc_t> ref(n);

    for (int i = 0; i < n; i++) {
        a[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
        b[i] = i * 0.3f + 0.5f;
    }

    reference_volk_32fc_32f_multiply_32fc(ref.data(), a.data(), b.data(), n);
    volk_32fc_32f_multiply_32fc(result.data(), a.data(), b.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(result[i].real(), ref[i].real(), 1e-5);
        EXPECT_NEAR(result[i].imag(), ref[i].imag(), 1e-5);
    }
}

TEST(volk_32fc_32f_multiply_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_32f_multiply_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_32f_multiply_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_32f_multiply_32fc_test, Size1000) { test_case(1000); }
