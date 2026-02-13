#include <arm_neon.h>

void volk_32f_x2_multiply_32f(float* cVector, const float* aVector, const float* bVector, unsigned int num_points)
{
    unsigned int n = num_points;
    float* c = cVector;
    const float* a = aVector;
    const float* b = bVector;

    while (n >= 8) {
        float32x4_t a0 = vld1q_f32(a);
        float32x4_t a1 = vld1q_f32(a + 4);
        float32x4_t b0 = vld1q_f32(b);
        float32x4_t b1 = vld1q_f32(b + 4);

        vst1q_f32(c, vmulq_f32(a0, b0));
        vst1q_f32(c + 4, vmulq_f32(a1, b1));

        a += 8;
        b += 8;
        c += 8;
        n -= 8;
    }

    if (n >= 4) {
        vst1q_f32(c, vmulq_f32(vld1q_f32(a), vld1q_f32(b)));
        a += 4;
        b += 4;
        c += 4;
        n -= 4;
    }

    while (n > 0) {
        *c++ = *a++ * *b++;
        n--;
    }
}
