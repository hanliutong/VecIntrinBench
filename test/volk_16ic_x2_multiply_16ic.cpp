#include <gtest/gtest.h>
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


#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_16ic_x2_multiply_16ic(lv_16sc_t* result,
                                        const lv_16sc_t* in_a,
                                        const lv_16sc_t* in_b,
                                        unsigned int num_points);

TEST(Volk16icX2Multiply16ic, Size1)
{
    std::vector<lv_16sc_t> a(1), b(1), result(1);
    a[0] = lv_cmake(10, 20);
    b[0] = lv_cmake(30, 40);
    volk_16ic_x2_multiply_16ic(result.data(), a.data(), b.data(), 1);
    lv_16sc_t expected = a[0] * b[0];
    EXPECT_EQ(lv_creal(result[0]), lv_creal(expected));
    EXPECT_EQ(lv_cimag(result[0]), lv_cimag(expected));
}

TEST(Volk16icX2Multiply16ic, Size7)
{
    std::vector<lv_16sc_t> a(7), b(7), result(7);
    for (int i = 0; i < 7; i++) {
        a[i] = lv_cmake(i + 1, i + 2);
        b[i] = lv_cmake(i + 3, i + 4);
    }
    volk_16ic_x2_multiply_16ic(result.data(), a.data(), b.data(), 7);
    for (int i = 0; i < 7; i++) {
        lv_16sc_t expected = a[i] * b[i];
        EXPECT_EQ(lv_creal(result[i]), lv_creal(expected));
        EXPECT_EQ(lv_cimag(result[i]), lv_cimag(expected));
    }
}

TEST(Volk16icX2Multiply16ic, Size64)
{
    std::vector<lv_16sc_t> a(64), b(64), result(64);
    for (int i = 0; i < 64; i++) {
        a[i] = lv_cmake((i % 10) + 1, (i % 8) + 1);
        b[i] = lv_cmake((i % 12) + 1, (i % 9) + 1);
    }
    volk_16ic_x2_multiply_16ic(result.data(), a.data(), b.data(), 64);
    for (int i = 0; i < 64; i++) {
        lv_16sc_t expected = a[i] * b[i];
        EXPECT_EQ(lv_creal(result[i]), lv_creal(expected));
        EXPECT_EQ(lv_cimag(result[i]), lv_cimag(expected));
    }
}

TEST(Volk16icX2Multiply16ic, Size1000)
{
    std::vector<lv_16sc_t> a(1000), b(1000), result(1000);
    for (int i = 0; i < 1000; i++) {
        a[i] = lv_cmake((i % 50) + 1, (i % 40) + 1);
        b[i] = lv_cmake((i % 60) + 1, (i % 45) + 1);
    }
    volk_16ic_x2_multiply_16ic(result.data(), a.data(), b.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        lv_16sc_t expected = a[i] * b[i];
        EXPECT_EQ(lv_creal(result[i]), lv_creal(expected));
        EXPECT_EQ(lv_cimag(result[i]), lv_cimag(expected));
    }
}
