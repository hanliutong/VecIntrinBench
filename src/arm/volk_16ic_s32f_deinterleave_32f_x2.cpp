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

void volk_16ic_s32f_deinterleave_32f_x2(float* iBuffer,
                                         float* qBuffer,
                                         const lv_16sc_t* complexVector,
                                         const float scalar,
                                         unsigned int num_points)
{
    const int16_t* complexVectorPtr = (const int16_t*)complexVector;
    float* iBufferPtr = iBuffer;
    float* qBufferPtr = qBuffer;
    const unsigned int eighthPoints = num_points / 8;
    const float iScalar = 1.f / scalar;
    const float32x4_t invScalar = vdupq_n_f32(iScalar);

    for (unsigned int number = 0; number < eighthPoints; number++) {
        int16x8x2_t cplx0 = vld2q_s16(complexVectorPtr);

        int32x4_t i_lo = vmovl_s16(vget_low_s16(cplx0.val[0]));
        int32x4_t q_lo = vmovl_s16(vget_low_s16(cplx0.val[1]));
        int32x4_t i_hi = vmovl_s16(vget_high_s16(cplx0.val[0]));
        int32x4_t q_hi = vmovl_s16(vget_high_s16(cplx0.val[1]));

        float32x4_t iFloat_lo = vmulq_f32(vcvtq_f32_s32(i_lo), invScalar);
        float32x4_t qFloat_lo = vmulq_f32(vcvtq_f32_s32(q_lo), invScalar);
        float32x4_t iFloat_hi = vmulq_f32(vcvtq_f32_s32(i_hi), invScalar);
        float32x4_t qFloat_hi = vmulq_f32(vcvtq_f32_s32(q_hi), invScalar);

        vst1q_f32(iBufferPtr, iFloat_lo);
        vst1q_f32(iBufferPtr + 4, iFloat_hi);
        vst1q_f32(qBufferPtr, qFloat_lo);
        vst1q_f32(qBufferPtr + 4, qFloat_hi);

        complexVectorPtr += 16;
        iBufferPtr += 8;
        qBufferPtr += 8;
    }

    for (unsigned int number = eighthPoints * 8; number < num_points; number++) {
        *iBufferPtr++ = (float)(*complexVectorPtr++) / scalar;
        *qBufferPtr++ = (float)(*complexVectorPtr++) / scalar;
    }
}
