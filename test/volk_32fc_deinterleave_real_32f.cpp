#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_deinterleave_real_32f(float* iBuffer, const lv_32fc_t* complexVector, unsigned int num_points);

static void reference_volk_32fc_deinterleave_real_32f(float* iBuffer, const lv_32fc_t* complexVector, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        iBuffer[i] = complexVector[i].real();
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    std::vector<float> result(n);
    std::vector<float> ref(n);

    for (int i = 0; i < n; i++) {
        input[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
    }

    reference_volk_32fc_deinterleave_real_32f(ref.data(), input.data(), n);
    volk_32fc_deinterleave_real_32f(result.data(), input.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_FLOAT_EQ(result[i], ref[i]);
    }
}

TEST(volk_32fc_deinterleave_real_32f_test, Size1)    { test_case(1); }
TEST(volk_32fc_deinterleave_real_32f_test, Size7)    { test_case(7); }
TEST(volk_32fc_deinterleave_real_32f_test, Size64)   { test_case(64); }
TEST(volk_32fc_deinterleave_real_32f_test, Size1000) { test_case(1000); }