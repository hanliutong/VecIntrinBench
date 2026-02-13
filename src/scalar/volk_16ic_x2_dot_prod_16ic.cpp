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

static inline int16_t sat_adds16i(int16_t a, int16_t b)
{
    int32_t sum = (int32_t)a + (int32_t)b;
    if (sum > 32767)
        return 32767;
    if (sum < -32768)
        return -32768;
    return (int16_t)sum;
}

void volk_16ic_x2_dot_prod_16ic(lv_16sc_t* result,
                                 const lv_16sc_t* in_a,
                                 const lv_16sc_t* in_b,
                                 unsigned int num_points)
{
    result[0] = lv_cmake((int16_t)0, (int16_t)0);
    for (unsigned int n = 0; n < num_points; n++) {
        lv_16sc_t tmp = in_a[n] * in_b[n];
        result[0] = lv_cmake(sat_adds16i(lv_creal(result[0]), lv_creal(tmp)),
                             sat_adds16i(lv_cimag(result[0]), lv_cimag(tmp)));
    }
}
