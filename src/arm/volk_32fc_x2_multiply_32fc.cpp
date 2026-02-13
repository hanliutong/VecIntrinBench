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

void volk_32fc_x2_multiply_32fc(lv_32fc_t* cVector,
                                 const lv_32fc_t* aVector,
                                 const lv_32fc_t* bVector,
                                 unsigned int num_points)
{
    unsigned int n = num_points;
    lv_32fc_t* c = cVector;
    const lv_32fc_t* a = aVector;
    const lv_32fc_t* b = bVector;

    while (n >= 8) {
        float32x4x2_t a0 = vld2q_f32((const float*)a);
        float32x4x2_t b0 = vld2q_f32((const float*)b);
        float32x4x2_t a1 = vld2q_f32((const float*)(a + 4));
        float32x4x2_t b1 = vld2q_f32((const float*)(b + 4));

        float32x4x2_t c0, c1;

        c0.val[0] = vfmsq_f32(vmulq_f32(a0.val[0], b0.val[0]), a0.val[1], b0.val[1]);
        c1.val[0] = vfmsq_f32(vmulq_f32(a1.val[0], b1.val[0]), a1.val[1], b1.val[1]);

        c0.val[1] = vfmaq_f32(vmulq_f32(a0.val[0], b0.val[1]), a0.val[1], b0.val[0]);
        c1.val[1] = vfmaq_f32(vmulq_f32(a1.val[0], b1.val[1]), a1.val[1], b1.val[0]);

        vst2q_f32((float*)c, c0);
        vst2q_f32((float*)(c + 4), c1);

        a += 8;
        b += 8;
        c += 8;
        n -= 8;
    }

    if (n >= 4) {
        float32x4x2_t a0 = vld2q_f32((const float*)a);
        float32x4x2_t b0 = vld2q_f32((const float*)b);
        float32x4x2_t c0;
        c0.val[0] = vfmsq_f32(vmulq_f32(a0.val[0], b0.val[0]), a0.val[1], b0.val[1]);
        c0.val[1] = vfmaq_f32(vmulq_f32(a0.val[0], b0.val[1]), a0.val[1], b0.val[0]);
        vst2q_f32((float*)c, c0);
        a += 4;
        b += 4;
        c += 4;
        n -= 4;
    }

    while (n > 0) {
        *c++ = (*a++) * (*b++);
        n--;
    }
}
