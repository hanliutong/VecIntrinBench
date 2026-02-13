#include <stdint.h>
#include <complex>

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

void volk_32fc_x2_s32fc_multiply_conjugate_add2_32fc(lv_32fc_t* cVector,
                                                      const lv_32fc_t* aVector,
                                                      const lv_32fc_t* bVector,
                                                      const lv_32fc_t* scalar,
                                                      unsigned int num_points)
{
    const lv_32fc_t* aPtr = aVector;
    const lv_32fc_t* bPtr = bVector;
    lv_32fc_t* cPtr = cVector;
    unsigned int number = num_points;
    while (number >= 8) {
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
        number -= 8;
    }
    while (number-- > 0) {
        *cPtr++ = (*aPtr++) + lv_conj(*bPtr++) * (*scalar);
    }
}
