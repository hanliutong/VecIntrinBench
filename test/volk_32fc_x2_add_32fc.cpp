#include <gtest/gtest.h>
#include <vector>
#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }
template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }

extern void volk_32fc_x2_add_32fc(lv_32fc_t* cVector,
                                   const lv_32fc_t* aVector,
                                   const lv_32fc_t* bVector,
                                   unsigned int num_points);

static void test_case(int n)
{
    std::vector<lv_32fc_t> a(n);
    std::vector<lv_32fc_t> b(n);
    std::vector<lv_32fc_t> output(n);
    std::vector<lv_32fc_t> reference(n);
    
    for (int i = 0; i < n; i++) {
        a[i] = lv_cmake((float)i, (float)(i + 1));
        b[i] = lv_cmake((float)(n - i), (float)(n - i - 1));
        reference[i] = a[i] + b[i];
    }
    
    volk_32fc_x2_add_32fc(output.data(), a.data(), b.data(), n);
    
    for (int i = 0; i < n; i++) {
        EXPECT_NEAR(lv_creal(output[i]), lv_creal(reference[i]), 1e-6f);
        EXPECT_NEAR(lv_cimag(output[i]), lv_cimag(reference[i]), 1e-6f);
    }
}

TEST(volk_32fc_x2_add_32fc_test, Size1)    { test_case(1); }
TEST(volk_32fc_x2_add_32fc_test, Size7)    { test_case(7); }
TEST(volk_32fc_x2_add_32fc_test, Size64)   { test_case(64); }
TEST(volk_32fc_x2_add_32fc_test, Size1000) { test_case(1000); }
