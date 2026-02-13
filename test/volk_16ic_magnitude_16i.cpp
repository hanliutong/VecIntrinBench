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
#include <limits.h>

extern void volk_16ic_magnitude_16i(int16_t* magnitudeVector,
                                     const lv_16sc_t* complexVector,
                                     unsigned int num_points);

TEST(Volk16icMagnitude16i, Size1)
{
    std::vector<lv_16sc_t> input(1);
    std::vector<int16_t> output(1);
    input[0] = lv_cmake(3000, 4000);
    volk_16ic_magnitude_16i(output.data(), input.data(), 1);
    float expected = sqrtf((3000.0f / SHRT_MAX) * (3000.0f / SHRT_MAX) +
                           (4000.0f / SHRT_MAX) * (4000.0f / SHRT_MAX)) *
                     SHRT_MAX;
    EXPECT_NEAR(output[0], (int16_t)rintf(expected), 1);
}

TEST(Volk16icMagnitude16i, Size7)
{
    std::vector<lv_16sc_t> input(7);
    std::vector<int16_t> output(7);
    for (int i = 0; i < 7; i++) {
        input[i] = lv_cmake(i * 100, i * 200);
    }
    volk_16ic_magnitude_16i(output.data(), input.data(), 7);
    for (int i = 0; i < 7; i++) {
        float real = (i * 100.0f) / SHRT_MAX;
        float imag = (i * 200.0f) / SHRT_MAX;
        float expected = sqrtf(real * real + imag * imag) * SHRT_MAX;
        EXPECT_NEAR(output[i], (int16_t)rintf(expected), 2);
    }
}

TEST(Volk16icMagnitude16i, Size64)
{
    std::vector<lv_16sc_t> input(64);
    std::vector<int16_t> output(64);
    for (int i = 0; i < 64; i++) {
        input[i] = lv_cmake((i % 32) * 100, (i % 32) * 150);
    }
    volk_16ic_magnitude_16i(output.data(), input.data(), 64);
    for (int i = 0; i < 64; i++) {
        float real = ((i % 32) * 100.0f) / SHRT_MAX;
        float imag = ((i % 32) * 150.0f) / SHRT_MAX;
        float expected = sqrtf(real * real + imag * imag) * SHRT_MAX;
        EXPECT_NEAR(output[i], (int16_t)rintf(expected), 2);
    }
}

TEST(Volk16icMagnitude16i, Size1000)
{
    std::vector<lv_16sc_t> input(1000);
    std::vector<int16_t> output(1000);
    for (int i = 0; i < 1000; i++) {
        input[i] = lv_cmake((i % 100) * 50, (i % 80) * 60);
    }
    volk_16ic_magnitude_16i(output.data(), input.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        float real = ((i % 100) * 50.0f) / SHRT_MAX;
        float imag = ((i % 80) * 60.0f) / SHRT_MAX;
        float expected = sqrtf(real * real + imag * imag) * SHRT_MAX;
        EXPECT_NEAR(output[i], (int16_t)rintf(expected), 2);
    }
}
