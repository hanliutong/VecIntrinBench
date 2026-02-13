#include <stdint.h>
#include <complex>
#include <cmath>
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

void volk_32fc_s32f_magnitude_16i(int16_t* magnitudeVector,
                                  const lv_32fc_t* complexVector,
                                  const float scalar,
                                  unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;

    const float* complexVectorPtr = (const float*)complexVector;
    int16_t* magnitudeVectorPtr = magnitudeVector;
    float32x4_t vScalar = vdupq_n_f32(scalar);

    for (; number < eighth_points; number++) {
        float32x4x2_t input0 = vld2q_f32(complexVectorPtr);
        float32x4x2_t input1 = vld2q_f32(complexVectorPtr + 8);
        complexVectorPtr += 16;

        float32x4_t sumSquared0 = vfmaq_f32(
            vmulq_f32(input0.val[1], input0.val[1]), input0.val[0], input0.val[0]);
        float32x4_t sumSquared1 = vfmaq_f32(
            vmulq_f32(input1.val[1], input1.val[1]), input1.val[0], input1.val[0]);

        float32x4_t magnitude0 = vsqrtq_f32(sumSquared0);
        float32x4_t magnitude1 = vsqrtq_f32(sumSquared1);

        float32x4_t scaled0 = vmulq_f32(magnitude0, vScalar);
        float32x4_t scaled1 = vmulq_f32(magnitude1, vScalar);

        int32x4_t intVal0 = vcvtnq_s32_f32(scaled0);
        int32x4_t intVal1 = vcvtnq_s32_f32(scaled1);

        int16x4_t shortVal0 = vqmovn_s32(intVal0);
        int16x4_t shortVal1 = vqmovn_s32(intVal1);

        vst1_s16(magnitudeVectorPtr, shortVal0);
        vst1_s16(magnitudeVectorPtr + 4, shortVal1);
        magnitudeVectorPtr += 8;
    }

    number = eighth_points * 8;
    for (; number < num_points; number++) {
        float real = *complexVectorPtr++;
        float imag = *complexVectorPtr++;
        *magnitudeVectorPtr++ =
            (int16_t)rintf(scalar * sqrtf((real * real) + (imag * imag)));
    }
}
