#include <gtest/gtest.h>
#include <vector>
#include <complex>
#include <cmath>
#include <limits.h>

typedef std::complex<float> lv_32fc_t;
typedef std::complex<int16_t> lv_16sc_t;

extern void volk_32fc_convert_16ic(lv_16sc_t* outputVector,
                                    const lv_32fc_t* inputVector,
                                    unsigned int num_points);

static void reference_volk_32fc_convert_16ic(lv_16sc_t* outputVector,
                                               const lv_32fc_t* inputVector,
                                               unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        float r = inputVector[i].real();
        float im = inputVector[i].imag();
        r = std::max(std::min(r, (float)SHRT_MAX), (float)SHRT_MIN);
        im = std::max(std::min(im, (float)SHRT_MAX), (float)SHRT_MIN);
        outputVector[i] = lv_16sc_t((int16_t)rintf(r), (int16_t)rintf(im));
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    std::vector<lv_16sc_t> result(n);
    std::vector<lv_16sc_t> ref(n);

    for (int i = 0; i < n; i++) {
        input[i] = lv_32fc_t(i * 100.0f, (i + 1) * 150.0f);
    }

    reference_volk_32fc_convert_16ic(ref.data(), input.data(), n);
    volk_32fc_convert_16ic(result.data(), input.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_EQ(result[i].real(), ref[i].real());
        EXPECT_EQ(result[i].imag(), ref[i].imag());
    }
}

TEST(volk_32fc_convert_16ic_test, Size1)    { test_case(1); }
TEST(volk_32fc_convert_16ic_test, Size7)    { test_case(7); }
TEST(volk_32fc_convert_16ic_test, Size64)   { test_case(64); }
TEST(volk_32fc_convert_16ic_test, Size1000) { test_case(1000); }
