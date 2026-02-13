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

void volk_32fc_magnitude_squared_32f(float* magnitudeVector,
                                     const lv_32fc_t* complexVector,
                                     unsigned int num_points)
{
    unsigned int n = num_points;
    const float* in = (const float*)complexVector;
    float* out = magnitudeVector;

    while (n >= 4) {
        float32x4_t v0 = vld1q_f32(in);
        float32x4_t v1 = vld1q_f32(in + 4);

        v0 = vmulq_f32(v0, v0);
        v1 = vmulq_f32(v1, v1);

        float32x4_t mag = vpaddq_f32(v0, v1);

        vst1q_f32(out, mag);

        in += 8;
        out += 4;
        n -= 4;
    }

    if (n >= 2) {
        float32x4_t v0 = vld1q_f32(in);
        v0 = vmulq_f32(v0, v0);
        float32x2_t mag = vpadd_f32(vget_low_f32(v0), vget_high_f32(v0));
        vst1_f32(out, mag);
        in += 4;
        out += 2;
        n -= 2;
    }

    if (n > 0) {
        float re = *in++;
        float im = *in++;
        *out++ = (re * re) + (im * im);
    }
}
