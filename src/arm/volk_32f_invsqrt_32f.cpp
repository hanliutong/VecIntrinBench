#include <arm_neon.h>
#include <cmath>

void volk_32f_invsqrt_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    unsigned int number;
    const unsigned int quarter_points = num_points / 4;

    float* cPtr = cVector;
    const float* aPtr = aVector;

    for (number = 0; number < quarter_points; ++number) {
        float32x4_t a = vld1q_f32(aPtr);
        float32x4_t x0 = vrsqrteq_f32(a);

        float32x4_t x1 = vmulq_f32(x0, vrsqrtsq_f32(vmulq_f32(a, x0), x0));
        x1 = vmulq_f32(x1, vrsqrtsq_f32(vmulq_f32(a, x1), x1));

        uint32x4_t a_bits = vreinterpretq_u32_f32(a);
        uint32x4_t zero_mask = vceqq_u32(a_bits, vdupq_n_u32(0x00000000));
        uint32x4_t inf_mask = vceqq_u32(a_bits, vdupq_n_u32(0x7F800000));
        uint32x4_t special_mask = vorrq_u32(zero_mask, inf_mask);

        vst1q_f32(cPtr, vbslq_f32(special_mask, x0, x1));
        aPtr += 4;
        cPtr += 4;
    }

    for (number = quarter_points * 4; number < num_points; number++) {
        *cPtr++ = 1.0f / sqrtf(*aPtr++);
    }
}
