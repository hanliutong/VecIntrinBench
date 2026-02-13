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

void volk_32fc_x2_square_dist_32f(float* target,
                                   const lv_32fc_t* src0,
                                   const lv_32fc_t* points,
                                   unsigned int num_points)
{
    const unsigned int quarter_points = num_points / 4;
    unsigned int number;

    float32x4x2_t b_vec;
    float32x4_t diff_real, diff_imag, dist_sq;
    float32x4_t a_real = vdupq_n_f32(lv_creal(src0[0]));
    float32x4_t a_imag = vdupq_n_f32(lv_cimag(src0[0]));

    for (number = 0; number < quarter_points; ++number) {
        b_vec = vld2q_f32((float*)points);

        diff_real = vsubq_f32(a_real, b_vec.val[0]);
        diff_imag = vsubq_f32(a_imag, b_vec.val[1]);

        dist_sq = vfmaq_f32(vmulq_f32(diff_real, diff_real), diff_imag, diff_imag);

        vst1q_f32(target, dist_sq);
        points += 4;
        target += 4;
    }

    for (number = quarter_points * 4; number < num_points; ++number) {
        lv_32fc_t diff = src0[0] - *points++;
        *target++ = lv_creal(diff) * lv_creal(diff) + lv_cimag(diff) * lv_cimag(diff);
    }
}