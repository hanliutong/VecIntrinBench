#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <inttypes.h>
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


extern void volk_16ic_deinterleave_real_8i(int8_t* iBuffer, const lv_16sc_t* complexVector, unsigned int num_points);

static void reference(int8_t* iBuffer, const lv_16sc_t* complexVector, unsigned int num_points) {
    int16_t* ptr = (int16_t*)complexVector;
    for (unsigned int i = 0; i < num_points; i++) {
        iBuffer[i] = (int8_t)(*ptr++ >> 8);
        ptr++;
    }
}

static void test_case(int n) {
    std::vector<lv_16sc_t> input(n);
    std::vector<int8_t> expected(n), actual(n);
    
    for (int i = 0; i < n; i++) {
        int16_t real = (rand() % 65536) - 32768;
        int16_t imag = (rand() % 65536) - 32768;
        input[i] = lv_cmake((int16_t)real, (int16_t)imag);
    }
    
    reference(expected.data(), input.data(), n);
    volk_16ic_deinterleave_real_8i(actual.data(), input.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(expected[i], actual[i]) << "Mismatch at index " << i;
    }
}

TEST(V16icDeinterleaveReal8i, Size1) { test_case(1); }
TEST(V16icDeinterleaveReal8i, Size7) { test_case(7); }
TEST(V16icDeinterleaveReal8i, Size64) { test_case(64); }
TEST(V16icDeinterleaveReal8i, Size1000) { test_case(1000); }
