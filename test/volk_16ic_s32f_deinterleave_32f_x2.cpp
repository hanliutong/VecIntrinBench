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
#include <cmath>
#include <cstdint>

extern void volk_16ic_s32f_deinterleave_32f_x2(float* iBuffer,
                                                float* qBuffer,
                                                const lv_16sc_t* complexVector,
                                                const float scalar,
                                                unsigned int num_points);

TEST(Volk16icS32fDeinterleave32fX2, Size1)
{
    std::vector<lv_16sc_t> input(1);
    std::vector<float> iOut(1), qOut(1);
    input[0] = lv_cmake(1000, 2000);
    float scalar = 10.0f;
    volk_16ic_s32f_deinterleave_32f_x2(iOut.data(), qOut.data(), input.data(), scalar, 1);
    EXPECT_NEAR(iOut[0], 1000.0f / scalar, 0.01f);
    EXPECT_NEAR(qOut[0], 2000.0f / scalar, 0.01f);
}

TEST(Volk16icS32fDeinterleave32fX2, Size7)
{
    std::vector<lv_16sc_t> input(7);
    std::vector<float> iOut(7), qOut(7);
    float scalar = 100.0f;
    for (int i = 0; i < 7; i++) {
        input[i] = lv_cmake(i * 10, i * 20);
    }
    volk_16ic_s32f_deinterleave_32f_x2(iOut.data(), qOut.data(), input.data(), scalar, 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_NEAR(iOut[i], (i * 10.0f) / scalar, 0.01f);
        EXPECT_NEAR(qOut[i], (i * 20.0f) / scalar, 0.01f);
    }
}

TEST(Volk16icS32fDeinterleave32fX2, Size64)
{
    std::vector<lv_16sc_t> input(64);
    std::vector<float> iOut(64), qOut(64);
    float scalar = 50.0f;
    for (int i = 0; i < 64; i++) {
        input[i] = lv_cmake(i - 32, i + 100);
    }
    volk_16ic_s32f_deinterleave_32f_x2(iOut.data(), qOut.data(), input.data(), scalar, 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_NEAR(iOut[i], (i - 32.0f) / scalar, 0.01f);
        EXPECT_NEAR(qOut[i], (i + 100.0f) / scalar, 0.01f);
    }
}

TEST(Volk16icS32fDeinterleave32fX2, Size1000)
{
    std::vector<lv_16sc_t> input(1000);
    std::vector<float> iOut(1000), qOut(1000);
    float scalar = 200.0f;
    for (int i = 0; i < 1000; i++) {
        input[i] = lv_cmake((i % 200) - 100, (i % 150));
    }
    volk_16ic_s32f_deinterleave_32f_x2(
        iOut.data(), qOut.data(), input.data(), scalar, 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(iOut[i], ((i % 200) - 100.0f) / scalar, 0.01f);
        EXPECT_NEAR(qOut[i], ((i % 150) * 1.0f) / scalar, 0.01f);
    }
}
