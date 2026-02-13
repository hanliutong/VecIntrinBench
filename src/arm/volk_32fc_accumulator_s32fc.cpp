#include <arm_neon.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }

void volk_32fc_accumulator_s32fc(lv_32fc_t* result,
                                  const lv_32fc_t* inputBuffer,
                                  unsigned int num_points)
{
    const lv_32fc_t* aPtr = inputBuffer;
    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;

    float32x4_t in_vec;
    float32x4_t out_vec0 = vdupq_n_f32(0.f);
    float32x4_t out_vec1 = vdupq_n_f32(0.f);
    float32x4_t out_vec2 = vdupq_n_f32(0.f);
    float32x4_t out_vec3 = vdupq_n_f32(0.f);

    for (; number < eighthPoints; number++) {
        in_vec = vld1q_f32((float*)aPtr);
        out_vec0 = vaddq_f32(in_vec, out_vec0);
        aPtr += 2;

        in_vec = vld1q_f32((float*)aPtr);
        out_vec1 = vaddq_f32(in_vec, out_vec1);
        aPtr += 2;

        in_vec = vld1q_f32((float*)aPtr);
        out_vec2 = vaddq_f32(in_vec, out_vec2);
        aPtr += 2;

        in_vec = vld1q_f32((float*)aPtr);
        out_vec3 = vaddq_f32(in_vec, out_vec3);
        aPtr += 2;
    }

    out_vec0 = vaddq_f32(out_vec0, out_vec1);
    out_vec2 = vaddq_f32(out_vec2, out_vec3);
    out_vec0 = vaddq_f32(out_vec0, out_vec2);

    float32x2_t low = vget_low_f32(out_vec0);
    float32x2_t high = vget_high_f32(out_vec0);
    float32x2_t sum = vadd_f32(low, high);

    lv_32fc_t returnValue = lv_cmake(vget_lane_f32(sum, 0), vget_lane_f32(sum, 1));

    for (number = eighthPoints * 8; number < num_points; number++) {
        returnValue += (*aPtr++);
    }

    *result = returnValue;
}
