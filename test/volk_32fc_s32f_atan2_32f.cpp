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

extern void volk_32fc_s32f_atan2_32f(float* outputVector, const lv_32fc_t* inputVector, const float normalizeFactor, unsigned int num_points);

static void reference_volk_32fc_s32f_atan2_32f(float* outputVector, const lv_32fc_t* inputVector, const float normalizeFactor, unsigned int num_points) {
    const float invNormalizeFactor = 1.f / normalizeFactor;
    for (unsigned int i = 0; i < num_points; i++) {
        float re = lv_creal(inputVector[i]);
        float im = lv_cimag(inputVector[i]);
        outputVector[i] = std::atan2(im, re) * invNormalizeFactor;
    }
}

static void test_case(int n) {
    std::vector<lv_32fc_t> input(n);
    std::vector<float> ref_output(n);
    std::vector<float> test_output(n);
    
    for (int i = 0; i < n; i++) {
        float angle = 2.0f * M_PI * i / n;
        input[i] = lv_cmake(std::cos(angle), std::sin(angle));
    }
    
    float normalizeFactor = 1.0f;
    reference_volk_32fc_s32f_atan2_32f(ref_output.data(), input.data(), normalizeFactor, n);
    volk_32fc_s32f_atan2_32f(test_output.data(), input.data(), normalizeFactor, n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(ref_output[i], test_output[i], 1e-5f);
    }
}

TEST(volk_32fc_s32f_atan2_32f_test, Size1)    { test_case(1); }
TEST(volk_32fc_s32f_atan2_32f_test, Size7)    { test_case(7); }
TEST(volk_32fc_s32f_atan2_32f_test, Size64)   { test_case(64); }
TEST(volk_32fc_s32f_atan2_32f_test, Size1000) { test_case(1000); }
