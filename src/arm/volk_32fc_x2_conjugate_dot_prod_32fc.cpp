#include <stdint.h>
#include <complex>
#include <arm_neon.h>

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

void volk_32fc_x2_conjugate_dot_prod_32fc(lv_32fc_t* result,
                                           const lv_32fc_t* input,
                                           const lv_32fc_t* taps,
                                           unsigned int num_points)
{
    unsigned int n = num_points;
    const lv_32fc_t* a = input;
    const lv_32fc_t* b = taps;

    float32x4_t acc0_r = vdupq_n_f32(0);
    float32x4_t acc0_i = vdupq_n_f32(0);
    float32x4_t acc1_r = vdupq_n_f32(0);
    float32x4_t acc1_i = vdupq_n_f32(0);

    while (n >= 8) {
        float32x4x2_t a0 = vld2q_f32((const float*)a);
        float32x4x2_t b0 = vld2q_f32((const float*)b);
        float32x4x2_t a1 = vld2q_f32((const float*)(a + 4));
        float32x4x2_t b1 = vld2q_f32((const float*)(b + 4));

        acc0_r = vfmaq_f32(acc0_r, a0.val[0], b0.val[0]);
        acc0_r = vfmaq_f32(acc0_r, a0.val[1], b0.val[1]);
        acc0_i = vfmaq_f32(acc0_i, a0.val[1], b0.val[0]);
        acc0_i = vfmsq_f32(acc0_i, a0.val[0], b0.val[1]);

        acc1_r = vfmaq_f32(acc1_r, a1.val[0], b1.val[0]);
        acc1_r = vfmaq_f32(acc1_r, a1.val[1], b1.val[1]);
        acc1_i = vfmaq_f32(acc1_i, a1.val[1], b1.val[0]);
        acc1_i = vfmsq_f32(acc1_i, a1.val[0], b1.val[1]);

        a += 8;
        b += 8;
        n -= 8;
    }

    if (n >= 4) {
        float32x4x2_t a0 = vld2q_f32((const float*)a);
        float32x4x2_t b0 = vld2q_f32((const float*)b);

        acc0_r = vfmaq_f32(acc0_r, a0.val[0], b0.val[0]);
        acc0_r = vfmaq_f32(acc0_r, a0.val[1], b0.val[1]);
        acc0_i = vfmaq_f32(acc0_i, a0.val[1], b0.val[0]);
        acc0_i = vfmsq_f32(acc0_i, a0.val[0], b0.val[1]);

        a += 4;
        b += 4;
        n -= 4;
    }

    acc0_r = vaddq_f32(acc0_r, acc1_r);
    acc0_i = vaddq_f32(acc0_i, acc1_i);

    float32x2_t sum_r = vadd_f32(vget_low_f32(acc0_r), vget_high_f32(acc0_r));
    float32x2_t sum_i = vadd_f32(vget_low_f32(acc0_i), vget_high_f32(acc0_i));
    sum_r = vpadd_f32(sum_r, sum_r);
    sum_i = vpadd_f32(sum_i, sum_i);

    float res_r = vget_lane_f32(sum_r, 0);
    float res_i = vget_lane_f32(sum_i, 0);

    while (n > 0) {
        res_r += lv_creal(*a) * lv_creal(*b) + lv_cimag(*a) * lv_cimag(*b);
        res_i += lv_cimag(*a) * lv_creal(*b) - lv_creal(*a) * lv_cimag(*b);
        a++;
        b++;
        n--;
    }

    *result = lv_cmake(res_r, res_i);
}