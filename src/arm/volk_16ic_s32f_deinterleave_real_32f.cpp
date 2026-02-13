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

void volk_16ic_s32f_deinterleave_real_32f(float* iBuffer,
                                           const lv_16sc_t* complexVector,
                                           const float scalar,
                                           unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int quarter_points = num_points / 4;

    float* iBufferPtr = iBuffer;
    const int16_t* complexVectorPtr = (const int16_t*)complexVector;
    const float invScalar = 1.0f / scalar;
    float32x4_t vInvScalar = vdupq_n_f32(invScalar);

    for (; number < quarter_points; number++) {
        int16x4x2_t input = vld2_s16(complexVectorPtr);
        complexVectorPtr += 8;

        int32x4_t iInt = vmovl_s16(input.val[0]);
        float32x4_t iFloat = vcvtq_f32_s32(iInt);
        iFloat = vmulq_f32(iFloat, vInvScalar);

        vst1q_f32(iBufferPtr, iFloat);
        iBufferPtr += 4;
    }

    number = quarter_points * 4;
    complexVectorPtr = (const int16_t*)&complexVector[number];
    for (; number < num_points; number++) {
        *iBufferPtr++ = ((float)(*complexVectorPtr++)) * invScalar;
        complexVectorPtr++;
    }
}
