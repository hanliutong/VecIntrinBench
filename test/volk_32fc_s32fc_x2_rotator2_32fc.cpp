#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include <stdint.h>
#include <complex>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }
template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }
template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

extern void volk_32fc_s32fc_x2_rotator2_32fc(lv_32fc_t* outVector,
                                              const lv_32fc_t* inVector,
                                              const lv_32fc_t* phase_inc,
                                              lv_32fc_t* phase,
                                              unsigned int num_points);

static void reference_volk_32fc_s32fc_x2_rotator2_32fc(lv_32fc_t* outVector,
                                                        const lv_32fc_t* inVector,
                                                        const lv_32fc_t* phase_inc,
                                                        lv_32fc_t* phase,
                                                        unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        outVector[i] = inVector[i] * (*phase);
        (*phase) *= (*phase_inc);
    }
}

static void test_case(int n)
{
    std::vector<lv_32fc_t> input(n);
    std::vector<lv_32fc_t> output(n);
    std::vector<lv_32fc_t> reference(n);
    
    lv_32fc_t phase_inc = lv_cmake(std::cos(0.1f), std::sin(0.1f));
    lv_32fc_t phase = lv_cmake(1.0f, 0.0f);
    lv_32fc_t phase_ref = phase;
    
    for (int i = 0; i < n; i++) {
        input[i] = lv_cmake(std::cos(2.0f * M_PI * i / n), std::sin(2.0f * M_PI * i / n));
    }
    
    reference_volk_32fc_s32fc_x2_rotator2_32fc(reference.data(), input.data(), &phase_inc, &phase_ref, n);
    volk_32fc_s32fc_x2_rotator2_32fc(output.data(), input.data(), &phase_inc, &phase, n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(lv_creal(output[i]), lv_creal(reference[i]), 1e-4f);
        EXPECT_NEAR(lv_cimag(output[i]), lv_cimag(reference[i]), 1e-4f);
    }
}

TEST(volk_32fc_s32fc_x2_rotator2_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_s32fc_x2_rotator2_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_s32fc_x2_rotator2_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_s32fc_x2_rotator2_32fc_test, Size1000) { test_case(1000); }
