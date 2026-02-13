#include <stdint.h>
#include <complex>
#include <limits.h>
#include <float.h>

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

void volk_32fc_index_min_16u(uint16_t* target,
                              const lv_32fc_t* source,
                              uint32_t num_points)
{
    num_points = (num_points > USHRT_MAX) ? USHRT_MAX : num_points;

    float sq_dist = 0.0;
    float min = FLT_MAX;
    uint16_t index = 0;

    for (uint32_t i = 0; i < num_points; ++i) {
        sq_dist = lv_creal(source[i]) * lv_creal(source[i]) +
                  lv_cimag(source[i]) * lv_cimag(source[i]);

        if (sq_dist < min) {
            index = i;
            min = sq_dist;
        }
    }
    target[0] = index;
}
