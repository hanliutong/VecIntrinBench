#include <arm_neon.h>
#include <complex>
#include <cmath>
#include <limits.h>

typedef std::complex<float> lv_32fc_t;
typedef std::complex<int16_t> lv_16sc_t;

void volk_32fc_convert_16ic(lv_16sc_t* outputVector,
                             const lv_32fc_t* inputVector,
                             unsigned int num_points)
{
    const unsigned int neon_iters = num_points / 4;

    float32_t* inputVectorPtr = (float32_t*)inputVector;
    int16_t* outputVectorPtr = (int16_t*)outputVector;

    const float min_val_f = (float)SHRT_MIN;
    const float max_val_f = (float)SHRT_MAX;
    float32_t aux;
    unsigned int i;

    const float32x4_t min_val = vmovq_n_f32(min_val_f);
    const float32x4_t max_val = vmovq_n_f32(max_val_f);
    float32x4_t ret1, ret2, a, b;

    int32x4_t toint_a = { 0, 0, 0, 0 }, toint_b = { 0, 0, 0, 0 };
    int16x4_t intInputVal1, intInputVal2;
    int16x8_t res;

    for (i = 0; i < neon_iters; i++) {
        a = vld1q_f32((const float32_t*)(inputVectorPtr));
        inputVectorPtr += 4;
        b = vld1q_f32((const float32_t*)(inputVectorPtr));
        inputVectorPtr += 4;

        ret1 = vmaxq_f32(vminq_f32(a, max_val), min_val);
        ret2 = vmaxq_f32(vminq_f32(b, max_val), min_val);

        toint_a = vcvtq_s32_f32(vrndiq_f32(ret1));
        toint_b = vcvtq_s32_f32(vrndiq_f32(ret2));

        intInputVal1 = vqmovn_s32(toint_a);
        intInputVal2 = vqmovn_s32(toint_b);

        res = vcombine_s16(intInputVal1, intInputVal2);
        vst1q_s16((int16_t*)outputVectorPtr, res);
        outputVectorPtr += 8;
    }

    for (i = neon_iters * 8; i < num_points * 2; i++) {
        aux = *inputVectorPtr++;
        if (aux > max_val_f)
            aux = max_val_f;
        else if (aux < min_val_f)
            aux = min_val_f;
        *outputVectorPtr++ = (int16_t)rintf(aux);
    }
}
