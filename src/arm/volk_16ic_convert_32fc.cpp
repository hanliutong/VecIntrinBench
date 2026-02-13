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



void volk_16ic_convert_32fc(lv_32fc_t* outputVector, const lv_16sc_t* inputVector, unsigned int num_points) {
    const int16_t* _in = (const int16_t*)inputVector;
    float* _out = (float*)outputVector;
    unsigned int n = num_points;

    while (n >= 8) {
        int16x4_t v0 = vld1_s16(_in);
        int16x4_t v1 = vld1_s16(_in + 4);
        int16x4_t v2 = vld1_s16(_in + 8);
        int16x4_t v3 = vld1_s16(_in + 12);

        vst1q_f32(_out, vcvtq_f32_s32(vmovl_s16(v0)));
        vst1q_f32(_out + 4, vcvtq_f32_s32(vmovl_s16(v1)));
        vst1q_f32(_out + 8, vcvtq_f32_s32(vmovl_s16(v2)));
        vst1q_f32(_out + 12, vcvtq_f32_s32(vmovl_s16(v3)));

        _in += 16;
        _out += 16;
        n -= 8;
    }

    while (n--) {
        *_out++ = (float)*_in++;
        *_out++ = (float)*_in++;
    }
}
