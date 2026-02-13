#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

extern void volk_32fc_accumulator_s32fc(lv_32fc_t* result,
                                         const lv_32fc_t* inputBuffer,
                                         unsigned int num_points);

static void reference_volk_32fc_accumulator_s32fc(lv_32fc_t* result,
                                                    const lv_32fc_t* inputBuffer,
                                                    unsigned int num_points)
{
    lv_32fc_t sum(0.0f, 0.0f);
    for (unsigned int i = 0; i < num_points; i++) {
        sum += inputBuffer[i];
    }
    *result = sum;
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    lv_32fc_t result;
    lv_32fc_t ref;

    for (int i = 0; i < n; i++) {
        input[i] = lv_32fc_t(i * 0.1f, (i + 1) * 0.2f);
    }

    reference_volk_32fc_accumulator_s32fc(&ref, input.data(), n);
    volk_32fc_accumulator_s32fc(&result, input.data(), n);

    EXPECT_NEAR(result.real(), ref.real(), 1e-4);
    EXPECT_NEAR(result.imag(), ref.imag(), 1e-4);
}

TEST(volk_32fc_accumulator_s32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_accumulator_s32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_accumulator_s32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_accumulator_s32fc_test, Size1000) { test_case(1000); }
