#include <arm_neon.h>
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



void volk_16i_32fc_dot_prod_32fc(lv_32fc_t* result, const short* input, const lv_32fc_t* taps, unsigned int num_points)
{
    const unsigned int eighthPoints = num_points / 8;
    const short* inputPtr = input;
    const lv_32fc_t* tapsPtr = taps;

    float32x4_t real_acc0 = vdupq_n_f32(0);
    float32x4_t imag_acc0 = vdupq_n_f32(0);
    float32x4_t real_acc1 = vdupq_n_f32(0);
    float32x4_t imag_acc1 = vdupq_n_f32(0);

    for (unsigned int number = 0; number < eighthPoints; number++) {
        int16x8_t input16 = vld1q_s16(inputPtr);
        float32x4_t input_lo = vcvtq_f32_s32(vmovl_s16(vget_low_s16(input16)));
        float32x4_t input_hi = vcvtq_f32_s32(vmovl_s16(vget_high_s16(input16)));

        float32x4x2_t taps0 = vld2q_f32((const float*)tapsPtr);
        float32x4x2_t taps1 = vld2q_f32((const float*)(tapsPtr + 4));

        real_acc0 = vfmaq_f32(real_acc0, input_lo, taps0.val[0]);
        imag_acc0 = vfmaq_f32(imag_acc0, input_lo, taps0.val[1]);
        real_acc1 = vfmaq_f32(real_acc1, input_hi, taps1.val[0]);
        imag_acc1 = vfmaq_f32(imag_acc1, input_hi, taps1.val[1]);

        inputPtr += 8;
        tapsPtr += 8;
    }

    real_acc0 = vaddq_f32(real_acc0, real_acc1);
    imag_acc0 = vaddq_f32(imag_acc0, imag_acc1);

    float real_sum = vaddvq_f32(real_acc0);
    float imag_sum = vaddvq_f32(imag_acc0);

    lv_32fc_t returnValue = lv_cmake(real_sum, imag_sum);

    const float* bPtr = (const float*)tapsPtr;
    for (unsigned int number = eighthPoints * 8; number < num_points; number++) {
        returnValue += lv_cmake(inputPtr[0] * bPtr[0], inputPtr[0] * bPtr[1]);
        inputPtr += 1;
        bPtr += 2;
    }

    *result = returnValue;
}
