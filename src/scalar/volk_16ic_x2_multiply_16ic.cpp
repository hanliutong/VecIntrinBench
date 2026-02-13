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

void volk_16ic_x2_multiply_16ic(lv_16sc_t* result,
                                 const lv_16sc_t* in_a,
                                 const lv_16sc_t* in_b,
                                 unsigned int num_points)
{
    for (unsigned int n = 0; n < num_points; n++) {
        result[n] = in_a[n] * in_b[n];
    }
}
