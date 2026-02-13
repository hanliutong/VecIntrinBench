#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <complex>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;
typedef std::complex<int32_t> lv_32sc_t;
typedef std::complex<int64_t> lv_64sc_t;
typedef std::complex<float> lv_32fc_t;
typedef std::complex<double> lv_64fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i)
{
    return std::complex<T>(r, i);
}

template <typename T>
inline typename T::value_type lv_creal(const T& x)
{
    return x.real();
}

template <typename T>
inline typename T::value_type lv_cimag(const T& x)
{
    return x.imag();
}

template <typename T>
inline T lv_conj(const T& x)
{
    return std::conj(x);
}


extern void volk_16i_32fc_dot_prod_32fc(lv_32fc_t* result, const short* input, const lv_32fc_t* taps, unsigned int num_points);

static void reference(lv_32fc_t* result, const short* input, const lv_32fc_t* taps, unsigned int num_points) {
    lv_32fc_t acc = 0;
    for (unsigned i = 0; i < num_points; i++) {
        acc += taps[i] * (float)input[i];
    }
    *result = acc;
}

static void test_case(int n) {
    std::vector<short> input(n);
    std::vector<lv_32fc_t> taps(n);
    lv_32fc_t expected, actual;
    
    for (int i = 0; i < n; i++) {
        input[i] = (rand() % 2000) - 1000;
        taps[i] = lv_cmake((rand() % 2000 - 1000) / 1000.0f, (rand() % 2000 - 1000) / 1000.0f);
    }
    
    reference(&expected, input.data(), taps.data(), n);
    volk_16i_32fc_dot_prod_32fc(&actual, input.data(), taps.data(), n);
    
    EXPECT_NEAR(lv_creal(expected), lv_creal(actual), 0.03f);
    EXPECT_NEAR(lv_cimag(expected), lv_cimag(actual), 0.03f);
}

TEST(V16i32fcDotProd32fc, Size1) { test_case(1); }
TEST(V16i32fcDotProd32fc, Size7) { test_case(7); }
TEST(V16i32fcDotProd32fc, Size64) { test_case(64); }
TEST(V16i32fcDotProd32fc, Size1000) { test_case(1000); }
