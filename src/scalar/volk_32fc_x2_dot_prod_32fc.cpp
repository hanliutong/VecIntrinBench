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

void volk_32fc_x2_dot_prod_32fc(lv_32fc_t* result,
                                 const lv_32fc_t* input,
                                 const lv_32fc_t* taps,
                                 unsigned int num_points)
{
    float* res = (float*)result;
    float* in = (float*)input;
    float* tp = (float*)taps;
    unsigned int n_2_ccomplex_blocks = num_points / 2;
    float sum0[2] = { 0, 0 };
    float sum1[2] = { 0, 0 };
    unsigned int i = 0;
    for (i = 0; i < n_2_ccomplex_blocks; ++i) {
        sum0[0] += in[0] * tp[0] - in[1] * tp[1];
        sum0[1] += in[0] * tp[1] + in[1] * tp[0];
        sum1[0] += in[2] * tp[2] - in[3] * tp[3];
        sum1[1] += in[2] * tp[3] + in[3] * tp[2];
        in += 4;
        tp += 4;
    }
    res[0] = sum0[0] + sum1[0];
    res[1] = sum0[1] + sum1[1];
    if (num_points & 1) {
        *result += input[num_points - 1] * taps[num_points - 1];
    }
}
