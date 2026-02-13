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

extern void volk_32fc_index_min_32u(uint32_t* target, const lv_32fc_t* source, unsigned int num_points);

static void reference_volk_32fc_index_min_32u(uint32_t* target, const lv_32fc_t* source, unsigned int num_points) {
    float min = FLT_MAX;
    uint32_t index = 0;
    for (unsigned int i = 0; i < num_points; i++) {
        float re = lv_creal(source[i]);
        float im = lv_cimag(source[i]);
        float mag2 = re * re + im * im;
        if (mag2 < min) {
            min = mag2;
            index = i;
        }
    }
    *target = index;
}

static void test_case(int n) {
    std::vector<lv_32fc_t> input(n);
    for (int i = 0; i < n; i++) {
        float angle = 2.0f * M_PI * i / n;
        float mag = 1.0f + 0.5f * std::sin(i * 0.5f);
        input[i] = lv_cmake(mag * std::cos(angle), mag * std::sin(angle));
    }
    
    if (n > 5) {
        input[5] = lv_cmake(0.1f, 0.1f);
    }
    
    uint32_t ref_index, test_index;
    reference_volk_32fc_index_min_32u(&ref_index, input.data(), n);
    volk_32fc_index_min_32u(&test_index, input.data(), n);
    
    EXPECT_EQ(ref_index, test_index);
}

TEST(volk_32fc_index_min_32u_test, Size1)    { test_case(1); }
TEST(volk_32fc_index_min_32u_test, Size7)    { test_case(7); }
TEST(volk_32fc_index_min_32u_test, Size64)   { test_case(64); }
TEST(volk_32fc_index_min_32u_test, Size1000) { test_case(1000); }
