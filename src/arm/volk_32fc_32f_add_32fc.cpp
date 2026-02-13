#include <arm_neon.h>
#include <stdint.h>
#include <complex>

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

#ifndef __VOLK_PREFETCH
#define __VOLK_PREFETCH(addr)
#endif

void volk_32fc_32f_add_32fc(lv_32fc_t* cVector,
                             const lv_32fc_t* aVector,
                             const float* bVector,
                             unsigned int num_points)
{
    const unsigned int eighthPoints = num_points / 8;

    const float* aPtr = (const float*)aVector;
    const float* bPtr = bVector;
    float* cPtr = (float*)cVector;

    for (unsigned int number = 0; number < eighthPoints; number++) {
        float32x4_t a0 = vld1q_f32(aPtr);
        float32x4_t a1 = vld1q_f32(aPtr + 4);
        float32x4_t a2 = vld1q_f32(aPtr + 8);
        float32x4_t a3 = vld1q_f32(aPtr + 12);

        float32x4_t b0 = vld1q_f32(bPtr);
        float32x4_t b1 = vld1q_f32(bPtr + 4);
        __VOLK_PREFETCH(aPtr + 32);
        __VOLK_PREFETCH(bPtr + 16);

        float32x4x2_t b0_zip = vzipq_f32(b0, vdupq_n_f32(0));
        float32x4x2_t b1_zip = vzipq_f32(b1, vdupq_n_f32(0));

        vst1q_f32(cPtr, vaddq_f32(a0, b0_zip.val[0]));
        vst1q_f32(cPtr + 4, vaddq_f32(a1, b0_zip.val[1]));
        vst1q_f32(cPtr + 8, vaddq_f32(a2, b1_zip.val[0]));
        vst1q_f32(cPtr + 12, vaddq_f32(a3, b1_zip.val[1]));

        aPtr += 16;
        bPtr += 8;
        cPtr += 16;
    }

    for (unsigned int number = eighthPoints * 8; number < num_points; number++) {
        cVector[number] = aVector[number] + bVector[number];
    }
}
