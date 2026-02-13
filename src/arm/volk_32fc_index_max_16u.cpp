#include <stdint.h>
#include <complex>
#include <arm_neon.h>
#include <float.h>
#include <limits.h>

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

void volk_32fc_index_max_16u(uint16_t* target,
                              const lv_32fc_t* src0,
                              uint32_t num_points)
{
    num_points = (num_points > USHRT_MAX) ? USHRT_MAX : num_points;

    if (num_points == 0)
        return;

    const uint32_t quarter_points = num_points / 4;
    const lv_32fc_t* inputPtr = src0;

    uint32x4_t vec_indices = { 0, 1, 2, 3 };
    const uint32x4_t vec_incr = vdupq_n_u32(4);

    float32x4_t vec_max = vdupq_n_f32(0.0f);
    uint32x4_t vec_max_idx = vdupq_n_u32(0);

    for (uint32_t i = 0; i < quarter_points; i++) {
        float32x4x2_t cplx = vld2q_f32((const float*)inputPtr);
        inputPtr += 4;

        float32x4_t mag2 =
            vfmaq_f32(vmulq_f32(cplx.val[0], cplx.val[0]), cplx.val[1], cplx.val[1]);

        uint32x4_t gt_mask = vcgtq_f32(mag2, vec_max);
        vec_max_idx = vbslq_u32(gt_mask, vec_indices, vec_max_idx);

        vec_max = vmaxq_f32(mag2, vec_max);

        vec_indices = vaddq_u32(vec_indices, vec_incr);
    }

    float max_val = vmaxvq_f32(vec_max);
    uint32x4_t max_mask = vceqq_f32(vec_max, vdupq_n_f32(max_val));
    uint32x4_t idx_masked = vbslq_u32(max_mask, vec_max_idx, vdupq_n_u32(UINT32_MAX));
    uint32_t result_idx = vminvq_u32(idx_masked);

    for (uint32_t i = quarter_points * 4; i < num_points; i++) {
        float re = lv_creal(src0[i]);
        float im = lv_cimag(src0[i]);
        float mag2 = re * re + im * im;
        if (mag2 > max_val) {
            max_val = mag2;
            result_idx = i;
        }
    }

    *target = (uint16_t)result_idx;
}
