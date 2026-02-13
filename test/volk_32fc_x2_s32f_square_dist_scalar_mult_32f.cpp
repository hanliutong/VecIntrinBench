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


extern void volk_32fc_x2_s32f_square_dist_scalar_mult_32f(float* target, const lv_32fc_t* src0, const lv_32fc_t* points, float scalar, unsigned int num_points);


static void reference_func(float* target, const lv_32fc_t* src0, const lv_32fc_t* points, float scalar, unsigned int n) {
    lv_32fc_t symbol = *src0;
    for (unsigned int i = 0; i < n; i++) {
        lv_32fc_t diff = symbol - points[i];
        target[i] = scalar * (lv_creal(diff) * lv_creal(diff) + lv_cimag(diff) * lv_cimag(diff));
    }
}


static void test_case(int n)
{
    std::vector<lv_32fc_t> a(n);
    std::vector<float> output(n);
    std::vector<float> reference(n);
    lv_32fc_t src = lv_cmake(1.0f, 1.0f);
    float scalar = 2.0f;
    for (int i = 0; i < n; i++) {
        a[i] = lv_cmake((float)i * 0.1f, (float)i * 0.2f);
    }
    reference_func(reference.data(), &src, a.data(), scalar, n);
    volk_32fc_x2_s32f_square_dist_scalar_mult_32f(output.data(), &src, a.data(), scalar, n);
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(output[i], reference[i], 1e-2f);
    }

}

TEST(volk_32fc_x2_s32f_square_dist_scalar_mult_32f_test, Size1)    { test_case(1); }
TEST(volk_32fc_x2_s32f_square_dist_scalar_mult_32f_test, Size7)    { test_case(7); }
TEST(volk_32fc_x2_s32f_square_dist_scalar_mult_32f_test, Size64)   { test_case(64); }
TEST(volk_32fc_x2_s32f_square_dist_scalar_mult_32f_test, Size1000) { test_case(1000); }
