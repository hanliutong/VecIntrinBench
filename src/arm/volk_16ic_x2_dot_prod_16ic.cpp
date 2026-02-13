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
    unsigned int eighth_points = num_points / 8;
    unsigned int number;

    const lv_16sc_t* a_ptr = in_a;
    const lv_16sc_t* b_ptr = in_b;

    int16x8x2_t a_val, b_val;
    int16x8_t acc_real1 = vdupq_n_s16(0);
    int16x8_t acc_real2 = vdupq_n_s16(0);
    int16x8_t acc_imag1 = vdupq_n_s16(0);
    int16x8_t acc_imag2 = vdupq_n_s16(0);

    for (number = 0; number < eighth_points; ++number) {
        a_val = vld2q_s16((int16_t*)a_ptr);
        b_val = vld2q_s16((int16_t*)b_ptr);

        acc_real1 = vmlaq_s16(acc_real1, a_val.val[0], b_val.val[0]);
        acc_real2 = vmlsq_s16(acc_real2, a_val.val[1], b_val.val[1]);

        acc_imag1 = vmlaq_s16(acc_imag1, a_val.val[0], b_val.val[1]);
        acc_imag2 = vmlaq_s16(acc_imag2, a_val.val[1], b_val.val[0]);

        a_ptr += 8;
        b_ptr += 8;
    }

    int16x8_t acc_real = vqaddq_s16(acc_real1, acc_real2);
    int16x8_t acc_imag = vqaddq_s16(acc_imag1, acc_imag2);

    int16_t sum_real = vaddvq_s16(acc_real);
    int16_t sum_imag = vaddvq_s16(acc_imag);

    *result = lv_cmake(sum_real, sum_imag);

    for (number = eighth_points * 8; number < num_points; ++number) {
        lv_16sc_t tmp = in_a[number] * in_b[number];
        *result = lv_cmake(sat_adds16i(lv_creal(*result), lv_creal(tmp)),
                           sat_adds16i(lv_cimag(*result), lv_cimag(tmp)));
    }
}
