#include <gtest/gtest.h>
#include <vector>
#include <cstdint>
#include <complex>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<float> lv_32fc_t;

extern void volk_8ic_x2_s32f_multiply_conjugate_32fc(lv_32fc_t* cVector,
                                                       const lv_8sc_t* aVector,
                                                       const lv_8sc_t* bVector,
                                                       const float scalar,
                                                       unsigned int num_points);

static void reference_volk_8ic_x2_s32f_multiply_conjugate_32fc(lv_32fc_t* cVector,
                                                                 const lv_8sc_t* aVector,
                                                                 const lv_8sc_t* bVector,
                                                                 const float scalar,
                                                                 unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        lv_32fc_t a_float(static_cast<float>(aVector[i].real()), static_cast<float>(aVector[i].imag()));
        lv_32fc_t b_float(static_cast<float>(bVector[i].real()), static_cast<float>(bVector[i].imag()));
        cVector[i] = (a_float * std::conj(b_float)) / scalar;
    }
}

static void test_case(int n)
{
    std::vector<lv_8sc_t> a(n);
    std::vector<lv_8sc_t> b(n);
    std::vector<lv_32fc_t> result(n);
    std::vector<lv_32fc_t> ref(n);
    float scalar = 127.0f;

    for (int i = 0; i < n; i++) {
        a[i] = lv_8sc_t(i % 100 - 50, (i * 2) % 100 - 50);
        b[i] = lv_8sc_t((i * 3) % 100 - 50, (i * 5) % 100 - 50);
    }

    reference_volk_8ic_x2_s32f_multiply_conjugate_32fc(ref.data(), a.data(), b.data(), scalar, n);
    volk_8ic_x2_s32f_multiply_conjugate_32fc(result.data(), a.data(), b.data(), scalar, n);

    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(result[i].real(), ref[i].real(), 1e-4) << "Mismatch at index " << i;
        EXPECT_NEAR(result[i].imag(), ref[i].imag(), 1e-4) << "Mismatch at index " << i;
    }
}

TEST(volk_8ic_x2_s32f_multiply_conjugate_32fc_test, Size1)    { test_case(1); }
TEST(volk_8ic_x2_s32f_multiply_conjugate_32fc_test, Size7)    { test_case(7); }
TEST(volk_8ic_x2_s32f_multiply_conjugate_32fc_test, Size64)   { test_case(64); }
TEST(volk_8ic_x2_s32f_multiply_conjugate_32fc_test, Size1000) { test_case(1000); }
