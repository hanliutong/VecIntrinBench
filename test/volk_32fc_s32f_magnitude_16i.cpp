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

extern void volk_32fc_s32f_magnitude_16i(int16_t* magnitudeVector, const lv_32fc_t* complexVector, const float scalar, unsigned int num_points);

static void reference_volk_32fc_s32f_magnitude_16i(int16_t* magnitudeVector, const lv_32fc_t* complexVector, const float scalar, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        float re = lv_creal(complexVector[i]);
        float im = lv_cimag(complexVector[i]);
        magnitudeVector[i] = (int16_t)std::rintf(scalar * std::sqrt(re * re + im * im));
    }
}

static void test_case(int n) {
    std::vector<lv_32fc_t> input(n);
    std::vector<int16_t> ref_output(n);
    std::vector<int16_t> test_output(n);
    
    for (int i = 0; i < n; i++) {
        float angle = 2.0f * M_PI * i / n;
        input[i] = lv_cmake(3.0f * std::cos(angle), 4.0f * std::sin(angle));
    }
    
    float scalar = 10.0f;
    reference_volk_32fc_s32f_magnitude_16i(ref_output.data(), input.data(), scalar, n);
    volk_32fc_s32f_magnitude_16i(test_output.data(), input.data(), scalar, n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(ref_output[i], test_output[i]);
    }
}

TEST(volk_32fc_s32f_magnitude_16i_test, Size1)    { test_case(1); }
TEST(volk_32fc_s32f_magnitude_16i_test, Size7)    { test_case(7); }
TEST(volk_32fc_s32f_magnitude_16i_test, Size64)   { test_case(64); }
TEST(volk_32fc_s32f_magnitude_16i_test, Size1000) { test_case(1000); }
