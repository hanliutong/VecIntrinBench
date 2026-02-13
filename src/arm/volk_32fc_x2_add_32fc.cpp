#include <stdint.h>
#include <complex>
#include <arm_neon.h>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline typename T::value_type lv_creal(const T& x) { return x.real(); }
template <typename T>
inline typename T::value_type lv_cimag(const T& x) { return x.imag(); }

#define __VOLK_PREFETCH(addr)

void volk_32fc_x2_add_32fc(lv_32fc_t* cVector,
                            const lv_32fc_t* aVector,
                            const lv_32fc_t* bVector,
                            unsigned int num_points)
{
    const unsigned int quarterPoints = num_points / 4;
    const float* aPtr = (const float*)aVector;
    const float* bPtr = (const float*)bVector;
    float* cPtr = (float*)cVector;

    for (unsigned int number = 0; number < quarterPoints; number++) {
        float32x4_t a0 = vld1q_f32(aPtr);
        float32x4_t a1 = vld1q_f32(aPtr + 4);
        float32x4_t b0 = vld1q_f32(bPtr);
        float32x4_t b1 = vld1q_f32(bPtr + 4);
        __VOLK_PREFETCH(aPtr + 16);
        __VOLK_PREFETCH(bPtr + 16);

        vst1q_f32(cPtr, vaddq_f32(a0, b0));
        vst1q_f32(cPtr + 4, vaddq_f32(a1, b1));

        aPtr += 8;
        bPtr += 8;
        cPtr += 8;
    }

    for (unsigned int number = quarterPoints * 4; number < num_points; number++) {
        cVector[number] = aVector[number] + bVector[number];
    }
}
