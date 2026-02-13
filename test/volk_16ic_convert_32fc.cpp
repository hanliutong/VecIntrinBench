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


extern void volk_16ic_convert_32fc(lv_32fc_t* outputVector, const lv_16sc_t* inputVector, unsigned int num_points);

static void reference(lv_32fc_t* outputVector, const lv_16sc_t* inputVector, unsigned int num_points) {
    for (unsigned int i = 0; i < num_points; i++) {
        outputVector[i] = lv_cmake((float)lv_creal(inputVector[i]), (float)lv_cimag(inputVector[i]));
    }
}

static void test_case(int n) {
    std::vector<lv_16sc_t> input(n);
    std::vector<lv_32fc_t> expected(n), actual(n);
    
    for (int i = 0; i < n; i++) {
        int16_t real = (rand() % 2000) - 1000;
        int16_t imag = (rand() % 2000) - 1000;
        input[i] = lv_cmake((int16_t)real, (int16_t)imag);
    }
    
    reference(expected.data(), input.data(), n);
    volk_16ic_convert_32fc(actual.data(), input.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(lv_creal(expected[i]), lv_creal(actual[i]), 1e-5f);
        EXPECT_NEAR(lv_cimag(expected[i]), lv_cimag(actual[i]), 1e-5f);
    }
}

TEST(V16icConvert32fc, Size1) { test_case(1); }
TEST(V16icConvert32fc, Size7) { test_case(7); }
TEST(V16icConvert32fc, Size64) { test_case(64); }
TEST(V16icConvert32fc, Size1000) { test_case(1000); }
