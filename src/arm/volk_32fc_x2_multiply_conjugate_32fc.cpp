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


void volk_32fc_x2_multiply_conjugate_32fc(lv_32fc_t* cVector,
                                           const lv_32fc_t* aVector,
                                           const lv_32fc_t* bVector,
                                           unsigned int num_points)
{
    const lv_32fc_t* a_ptr = aVector;
    const lv_32fc_t* b_ptr = bVector;
    unsigned int quarter_points = num_points / 4;
    float32x4x2_t a_val, b_val, c_val;
    unsigned int number = 0;

    for (number = 0; number < quarter_points; ++number) {
        a_val = vld2q_f32((float*)a_ptr);
        b_val = vld2q_f32((float*)b_ptr);

        c_val.val[0] =
            vfmaq_f32(vmulq_f32(a_val.val[0], b_val.val[0]), a_val.val[1], b_val.val[1]);

        c_val.val[1] =
            vfmsq_f32(vmulq_f32(a_val.val[1], b_val.val[0]), a_val.val[0], b_val.val[1]);

        vst2q_f32((float*)cVector, c_val);

        a_ptr += 4;
        b_ptr += 4;
        cVector += 4;
    }

    for (number = quarter_points * 4; number < num_points; number++) {
        *cVector++ = (*a_ptr++) * lv_conj(*b_ptr++);
    }
}