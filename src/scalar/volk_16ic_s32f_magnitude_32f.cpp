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


#include <cstdint>
#include <cmath>

void volk_16ic_s32f_magnitude_32f(float* magnitudeVector,
                                   const lv_16sc_t* complexVector,
                                   const float scalar,
                                   unsigned int num_points)
{
    const int16_t* complexVectorPtr = (const int16_t*)complexVector;
    float* magnitudeVectorPtr = magnitudeVector;
    const float invScalar = 1.0f / scalar;
    for (unsigned int number = 0; number < num_points; number++) {
        float real = ((float)(*complexVectorPtr++)) * invScalar;
        float imag = ((float)(*complexVectorPtr++)) * invScalar;
        *magnitudeVectorPtr++ = sqrtf((real * real) + (imag * imag));
    }
}
