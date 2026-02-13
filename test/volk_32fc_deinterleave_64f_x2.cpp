#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_deinterleave_64f_x2(double* iBuffer, double* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points);

static void reference_volk_32fc_deinterleave_64f_x2(double* iBuffer, double* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        iBuffer[i] = (double)complexVector[i].real();
        qBuffer[i] = (double)complexVector[i].imag();
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    std::vector<double> i_result(n), q_result(n);
    std::vector<double> i_ref(n), q_ref(n);

    for (int i = 0; i < n; i++) {
        input[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
    }

    reference_volk_32fc_deinterleave_64f_x2(i_ref.data(), q_ref.data(), input.data(), n);
    volk_32fc_deinterleave_64f_x2(i_result.data(), q_result.data(), input.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_DOUBLE_EQ(i_result[i], i_ref[i]);
        EXPECT_DOUBLE_EQ(q_result[i], q_ref[i]);
    }
}

TEST(volk_32fc_deinterleave_64f_x2_test, Size1)    { test_case(1); }
TEST(volk_32fc_deinterleave_64f_x2_test, Size7)    { test_case(7); }
TEST(volk_32fc_deinterleave_64f_x2_test, Size64)   { test_case(64); }
TEST(volk_32fc_deinterleave_64f_x2_test, Size1000) { test_case(1000); }