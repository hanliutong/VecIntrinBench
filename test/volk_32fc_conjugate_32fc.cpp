#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_conjugate_32fc(lv_32fc_t* cVector,
                                      const lv_32fc_t* aVector,
                                      unsigned int num_points);

static void reference_volk_32fc_conjugate_32fc(lv_32fc_t* cVector,
                                                 const lv_32fc_t* aVector,
                                                 unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        cVector[i] = std::conj(aVector[i]);
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> a(n);
    std::vector<lv_32fc_t> result(n);
    std::vector<lv_32fc_t> ref(n);

    for (int i = 0; i < n; i++) {
        a[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
    }

    reference_volk_32fc_conjugate_32fc(ref.data(), a.data(), n);
    volk_32fc_conjugate_32fc(result.data(), a.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_FLOAT_EQ(result[i].real(), ref[i].real());
        EXPECT_FLOAT_EQ(result[i].imag(), ref[i].imag());
    }
}

TEST(volk_32fc_conjugate_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_conjugate_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_conjugate_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_conjugate_32fc_test, Size1000) { test_case(1000); }
