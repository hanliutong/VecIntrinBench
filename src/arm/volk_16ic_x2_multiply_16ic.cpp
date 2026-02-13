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


#include <arm_neon.h>
#include <cstdint>

void volk_16ic_x2_multiply_16ic(lv_16sc_t* result,
                                 const lv_16sc_t* in_a,
                                 const lv_16sc_t* in_b,
                                 unsigned int num_points)
{
    const lv_16sc_t* a_ptr = in_a;
    const lv_16sc_t* b_ptr = in_b;
    unsigned int eighth_points = num_points / 8;
    unsigned int number;

    int16x8x2_t a_val, b_val, c_val;
    int16x8_t tmp_real, tmp_imag;

    for (number = 0; number < eighth_points; ++number) {
        a_val = vld2q_s16((int16_t*)a_ptr);
        b_val = vld2q_s16((int16_t*)b_ptr);

        tmp_real = vmulq_s16(a_val.val[0], b_val.val[0]);
        tmp_real = vmlsq_s16(tmp_real, a_val.val[1], b_val.val[1]);

        tmp_imag = vmulq_s16(a_val.val[0], b_val.val[1]);
        tmp_imag = vmlaq_s16(tmp_imag, a_val.val[1], b_val.val[0]);

        c_val.val[0] = tmp_real;
        c_val.val[1] = tmp_imag;
        vst2q_s16((int16_t*)result, c_val);

        a_ptr += 8;
        b_ptr += 8;
        result += 8;
    }

    for (number = eighth_points * 8; number < num_points; number++) {
        *result++ = (*a_ptr++) * (*b_ptr++);
    }
}
