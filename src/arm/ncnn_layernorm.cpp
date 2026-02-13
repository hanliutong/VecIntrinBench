#include <arm_neon.h>
#include <cmath>

void layernorm(float* ptr, int size, float eps, const float* gamma_data, const float* beta_data)
{
    float32x4_t _mean = vdupq_n_f32(0.f);
    float mean = 0.f;
    {
        const float* ptr0 = ptr;
        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr0);
            _mean = vaddq_f32(_mean, _p);
            ptr0 += 4;
        }
        for (; i < size; i++)
        {
            mean += ptr0[0];
            ptr0++;
        }
    }
    mean += vaddvq_f32(_mean);
    mean = mean / size;
    _mean = vdupq_n_f32(mean);

    float32x4_t _var = vdupq_n_f32(0.f);
    float var = 0.f;
    {
        const float* ptr0 = ptr;
        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr0);
            _p = vsubq_f32(_p, _mean);
            _var = vmlaq_f32(_var, _p, _p);
            ptr0 += 4;
        }
        for (; i < size; i++)
        {
            float v = ptr0[0] - mean;
            var += v * v;
            ptr0++;
        }
    }

    var += vaddvq_f32(_var);
    var = 1.f / sqrtf(var / size + eps);
    mean = -mean * var;
    _var = vdupq_n_f32(var);
    _mean = vdupq_n_f32(mean);

    if (gamma_data && beta_data)
    {
        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            float32x4_t _gamma = vld1q_f32(gamma_data);
            float32x4_t _beta = vld1q_f32(beta_data);
            _p = vmlaq_f32(_mean, _p, _var);
            _p = vmlaq_f32(_beta, _p, _gamma);
            vst1q_f32(ptr, _p);
            ptr += 4;
            gamma_data += 4;
            beta_data += 4;
        }
        for (; i < size; i++)
        {
            ptr[0] = (ptr[0] * var + mean) * gamma_data[0] + beta_data[0];
            ptr++;
            gamma_data++;
            beta_data++;
        }
    }
    else
    {
        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            _p = vmlaq_f32(_mean, _p, _var);
            vst1q_f32(ptr, _p);
            ptr += 4;
        }
        for (; i < size; i++)
        {
            ptr[0] = ptr[0] * var + mean;
            ptr++;
        }
    }
}
