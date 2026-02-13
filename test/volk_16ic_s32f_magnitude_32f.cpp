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

extern void volk_16ic_s32f_magnitude_32f(float* magnitudeVector,
                                          const lv_16sc_t* complexVector,
                                          const float scalar,
                                          unsigned int num_points);

TEST(Volk16icS32fMagnitude32f, Size1)
{
    std::vector<lv_16sc_t> input(1);
    std::vector<float> output(1);
    input[0] = lv_cmake(3000, 4000);
    float scalar = 1000.0f;
    volk_16ic_s32f_magnitude_32f(output.data(), input.data(), scalar, 1);
    float expected = sqrtf((3000.0f / scalar) * (3000.0f / scalar) +
                           (4000.0f / scalar) * (4000.0f / scalar));
    EXPECT_NEAR(output[0], expected, 0.001f);
}

TEST(Volk16icS32fMagnitude32f, Size7)
{
    std::vector<lv_16sc_t> input(7);
    std::vector<float> output(7);
    float scalar = 100.0f;
    for (int i = 0; i < 7; i++) {
        input[i] = lv_cmake(i * 10, i * 20);
    }
    volk_16ic_s32f_magnitude_32f(output.data(), input.data(), scalar, 7);
    for (int i = 0; i < 7; i++) {
        float real = (i * 10.0f) / scalar;
        float imag = (i * 20.0f) / scalar;
        float expected = sqrtf(real * real + imag * imag);
        EXPECT_NEAR(output[i], expected, 0.001f);
    }
}

TEST(Volk16icS32fMagnitude32f, Size64)
{
    std::vector<lv_16sc_t> input(64);
    std::vector<float> output(64);
    float scalar = 50.0f;
    for (int i = 0; i < 64; i++) {
        input[i] = lv_cmake((i % 32) * 100, (i % 32) * 150);
    }
    volk_16ic_s32f_magnitude_32f(output.data(), input.data(), scalar, 64);
    for (int i = 0; i < 64; i++) {
        float real = ((i % 32) * 100.0f) / scalar;
        float imag = ((i % 32) * 150.0f) / scalar;
        float expected = sqrtf(real * real + imag * imag);
        EXPECT_NEAR(output[i], expected, 0.001f);
    }
}

TEST(Volk16icS32fMagnitude32f, Size1000)
{
    std::vector<lv_16sc_t> input(1000);
    std::vector<float> output(1000);
    float scalar = 200.0f;
    for (int i = 0; i < 1000; i++) {
        input[i] = lv_cmake((i % 100) * 50, (i % 80) * 60);
    }
    volk_16ic_s32f_magnitude_32f(output.data(), input.data(), scalar, 1000);
    for (int i = 0; i < 1000; i++) {
        float real = ((i % 100) * 50.0f) / scalar;
        float imag = ((i % 80) * 60.0f) / scalar;
        float expected = sqrtf(real * real + imag * imag);
        EXPECT_NEAR(output[i], expected, 0.001f);
    }
}
