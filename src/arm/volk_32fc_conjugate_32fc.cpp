#include <arm_neon.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

void volk_32fc_conjugate_32fc(lv_32fc_t* cVector,
                               const lv_32fc_t* aVector,
                               unsigned int num_points)
{
    unsigned int n = num_points;
    lv_32fc_t* c = cVector;
    const lv_32fc_t* a = aVector;

    const uint32x4_t sign_mask =
        vreinterpretq_u32_f32((float32x4_t){ 0.0f, -0.0f, 0.0f, -0.0f });

    while (n >= 4) {
        float32x4_t v0 = vld1q_f32((const float*)a);
        float32x4_t v1 = vld1q_f32((const float*)(a + 2));

        v0 = vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(v0), sign_mask));
        v1 = vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(v1), sign_mask));

        vst1q_f32((float*)c, v0);
        vst1q_f32((float*)(c + 2), v1);

        a += 4;
        c += 4;
        n -= 4;
    }

    while (n > 0) {
        *c++ = lv_conj(*a++);
        n--;
    }
}
