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
#include <cmath>

void volk_16ic_s32f_magnitude_32f(float* magnitudeVector,
                                   const lv_16sc_t* complexVector,
                                   const float scalar,
                                   unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighth_points = num_points / 8;

    const int16_t* complexVectorPtr = (const int16_t*)complexVector;
    float* magnitudeVectorPtr = magnitudeVector;
    const float invScalar = 1.0f / scalar;
    float32x4_t vInvScalar = vdupq_n_f32(invScalar);

    for (; number < eighth_points; number++) {
        int16x8x2_t input = vld2q_s16(complexVectorPtr);
        complexVectorPtr += 16;

        int32x4_t realInt0 = vmovl_s16(vget_low_s16(input.val[0]));
        int32x4_t imagInt0 = vmovl_s16(vget_low_s16(input.val[1]));
        int32x4_t realInt1 = vmovl_s16(vget_high_s16(input.val[0]));
        int32x4_t imagInt1 = vmovl_s16(vget_high_s16(input.val[1]));

        float32x4_t realFloat0 = vcvtq_f32_s32(realInt0);
        float32x4_t imagFloat0 = vcvtq_f32_s32(imagInt0);
        float32x4_t realFloat1 = vcvtq_f32_s32(realInt1);
        float32x4_t imagFloat1 = vcvtq_f32_s32(imagInt1);

        realFloat0 = vmulq_f32(realFloat0, vInvScalar);
        imagFloat0 = vmulq_f32(imagFloat0, vInvScalar);
        realFloat1 = vmulq_f32(realFloat1, vInvScalar);
        imagFloat1 = vmulq_f32(imagFloat1, vInvScalar);

        float32x4_t sumSquared0 =
            vfmaq_f32(vmulq_f32(imagFloat0, imagFloat0), realFloat0, realFloat0);
        float32x4_t result0 = vsqrtq_f32(sumSquared0);

        float32x4_t sumSquared1 =
            vfmaq_f32(vmulq_f32(imagFloat1, imagFloat1), realFloat1, realFloat1);
        float32x4_t result1 = vsqrtq_f32(sumSquared1);

        vst1q_f32(magnitudeVectorPtr, result0);
        vst1q_f32(magnitudeVectorPtr + 4, result1);
        magnitudeVectorPtr += 8;
    }

    number = eighth_points * 8;
    complexVectorPtr = (const int16_t*)&complexVector[number];
    for (; number < num_points; number++) {
        float real = ((float)(*complexVectorPtr++)) * invScalar;
        float imag = ((float)(*complexVectorPtr++)) * invScalar;
        *magnitudeVectorPtr++ = sqrtf((real * real) + (imag * imag));
    }
}
