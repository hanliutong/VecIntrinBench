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


extern void volk_32fc_x2_conjugate_dot_prod_32fc(lv_32fc_t* result, const lv_32fc_t* input, const lv_32fc_t* taps, unsigned int num_points);


static void reference_func(lv_32fc_t* result, const lv_32fc_t* input, const lv_32fc_t* taps, unsigned int num_points) {
    lv_32fc_t res = lv_cmake(0.f, 0.f);
    for (unsigned int i = 0; i < num_points; i++) {
        res += input[i] * lv_conj(taps[i]);
    }
    *result = res;
}


static void test_case(int n)
{
    std::vector<lv_32fc_t> a(n);
    std::vector<lv_32fc_t> b(n);
    std::vector<lv_32fc_t> output(n);
    std::vector<lv_32fc_t> reference(n);

    lv_32fc_t result, ref;
    for (int i = 0; i < n; i++) {
        a[i] = lv_cmake((float)i * 0.1f, (float)i * 0.2f);
        b[i] = lv_cmake((float)(n - i) * 0.1f, (float)(n - i) * 0.2f);
    }
    reference_func(&ref, a.data(), b.data(), n);
    volk_32fc_x2_conjugate_dot_prod_32fc(&result, a.data(), b.data(), n);
    // Tolerance scaled for accumulated float errors in large sums (FMA reordering)
    // For n=1000, near-zero imaginary parts can differ by ~5e-3 due to float accumulation
    float tol = std::max(1e-2f, 1e-4f * std::abs(lv_creal(ref)));
    EXPECT_NEAR(lv_creal(result), lv_creal(ref), tol);
    tol = std::max(1e-2f, 1e-4f * std::abs(lv_cimag(ref)));
    EXPECT_NEAR(lv_cimag(result), lv_cimag(ref), tol);

}

TEST(volk_32fc_x2_conjugate_dot_prod_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_x2_conjugate_dot_prod_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_x2_conjugate_dot_prod_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_x2_conjugate_dot_prod_32fc_test, Size1000) { test_case(1000); }
