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


extern void volk_16ic_deinterleave_16i_x2(int16_t* iBuffer, int16_t* qBuffer, const lv_16sc_t* complexVector, unsigned int num_points);

static void reference(int16_t* iBuffer, int16_t* qBuffer, const lv_16sc_t* complexVector, unsigned int num_points) {
    const int16_t* ptr = (const int16_t*)complexVector;
    for (unsigned int i = 0; i < num_points; i++) {
        iBuffer[i] = *ptr++;
        qBuffer[i] = *ptr++;
    }
}

static void test_case(int n) {
    std::vector<lv_16sc_t> input(n);
    std::vector<int16_t> expected_i(n), expected_q(n), actual_i(n), actual_q(n);
    
    for (int i = 0; i < n; i++) {
        int16_t real = (rand() % 2000) - 1000;
        int16_t imag = (rand() % 2000) - 1000;
        input[i] = lv_cmake((int16_t)real, (int16_t)imag);
    }
    
    reference(expected_i.data(), expected_q.data(), input.data(), n);
    volk_16ic_deinterleave_16i_x2(actual_i.data(), actual_q.data(), input.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(expected_i[i], actual_i[i]) << "I mismatch at index " << i;
        EXPECT_EQ(expected_q[i], actual_q[i]) << "Q mismatch at index " << i;
    }
}

TEST(V16icDeinterleave16iX2, Size1) { test_case(1); }
TEST(V16icDeinterleave16iX2, Size7) { test_case(7); }
TEST(V16icDeinterleave16iX2, Size64) { test_case(64); }
TEST(V16icDeinterleave16iX2, Size1000) { test_case(1000); }
