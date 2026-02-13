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

static inline void calculate_scaled_distances(float* target,
                                              const lv_32fc_t symbol,
                                              const lv_32fc_t* points,
                                              const float scalar,
                                              const unsigned int num_points)
{
    lv_32fc_t diff;
    for (unsigned int i = 0; i < num_points; ++i) {
        diff = symbol - *points++;
        *target++ =
            scalar * (lv_creal(diff) * lv_creal(diff) + lv_cimag(diff) * lv_cimag(diff));
    }
}
void volk_32fc_x2_s32f_square_dist_scalar_mult_32f(float* target,
                                                    const lv_32fc_t* src0,
                                                    const lv_32fc_t* points,
                                                    float scalar,
                                                    unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;
    const float32x4_t symbolReal = vdupq_n_f32(lv_creal(*src0));
    const float32x4_t symbolImag = vdupq_n_f32(lv_cimag(*src0));
    const float32x4_t vScalar = vdupq_n_f32(scalar);

    for (; number < eighthPoints; number++) {
        float32x4x2_t pts0 = vld2q_f32((const float*)points);
        float32x4x2_t pts1 = vld2q_f32((const float*)(points + 4));
        points += 8;

        float32x4_t diffReal0 = vsubq_f32(symbolReal, pts0.val[0]);
        float32x4_t diffImag0 = vsubq_f32(symbolImag, pts0.val[1]);
        float32x4_t diffReal1 = vsubq_f32(symbolReal, pts1.val[0]);
        float32x4_t diffImag1 = vsubq_f32(symbolImag, pts1.val[1]);

        float32x4_t result0 =
            vfmaq_f32(vmulq_f32(diffReal0, diffReal0), diffImag0, diffImag0);
        float32x4_t result1 =
            vfmaq_f32(vmulq_f32(diffReal1, diffReal1), diffImag1, diffImag1);

        result0 = vmulq_f32(result0, vScalar);
        result1 = vmulq_f32(result1, vScalar);

        vst1q_f32(target, result0);
        vst1q_f32(target + 4, result1);
        target += 8;
    }

    const unsigned int remaining = num_points - eighthPoints * 8;
    calculate_scaled_distances(target, *src0, points, scalar, remaining);
}