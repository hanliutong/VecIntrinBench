#include <stdint.h>
#include <complex>
#include <cmath>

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

void volk_32fc_s32f_magnitude_16i(int16_t* magnitudeVector,
                                  const lv_32fc_t* complexVector,
                                  const float scalar,
                                  unsigned int num_points)
{
    const float* complexVectorPtr = (float*)complexVector;
    int16_t* magnitudeVectorPtr = magnitudeVector;
    unsigned int number = 0;
    for (number = 0; number < num_points; number++) {
        float real = *complexVectorPtr++;
        float imag = *complexVectorPtr++;
        *magnitudeVectorPtr++ =
            (int16_t)rintf(scalar * sqrtf((real * real) + (imag * imag)));
    }
}
