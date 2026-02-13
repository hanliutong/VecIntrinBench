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

void volk_32fc_x2_divide_32fc(lv_32fc_t* cVector,
                               const lv_32fc_t* aVector,
                               const lv_32fc_t* bVector,
                               unsigned int num_points)
{
    lv_32fc_t* cPtr = cVector;
    const lv_32fc_t* aPtr = aVector;
    const lv_32fc_t* bPtr = bVector;

    float32x4x2_t aVal, bVal, cVal;
    float32x4_t bMagSq;

    const unsigned int quarterPoints = num_points / 4;
    unsigned int number = 0;

    for (; number < quarterPoints; number++) {
        aVal = vld2q_f32((const float*)(aPtr));
        bVal = vld2q_f32((const float*)(bPtr));
        aPtr += 4;
        bPtr += 4;
        bMagSq = vfmaq_f32(vmulq_f32(bVal.val[0], bVal.val[0]), bVal.val[1], bVal.val[1]);

        float32x4_t bMagSqInv = vdivq_f32(vdupq_n_f32(1.0f), bMagSq);

        cVal.val[0] =
            vfmaq_f32(vmulq_f32(aVal.val[0], bVal.val[0]), aVal.val[1], bVal.val[1]);
        cVal.val[0] = vmulq_f32(cVal.val[0], bMagSqInv);

        cVal.val[1] =
            vfmsq_f32(vmulq_f32(aVal.val[1], bVal.val[0]), aVal.val[0], bVal.val[1]);
        cVal.val[1] = vmulq_f32(cVal.val[1], bMagSqInv);

        vst2q_f32((float*)(cPtr), cVal);
        cPtr += 4;
    }

    for (number = quarterPoints * 4; number < num_points; number++) {
        *cPtr++ = (*aPtr++) / (*bPtr++);
    }
}