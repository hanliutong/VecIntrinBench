#include <arm_neon.h>
#include <cmath>

void instancenorm(float* data, int channels, int size, float* gamma_data = nullptr, float* beta_data = nullptr, bool affine = false, float eps = 0.001f)
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr0 = data + q * size;

        float sum = 0.f;
        float sqsum = 0.f;
        const float* ptr = ptr0;
        int i = 0;
        float32x4_t _sum = vdupq_n_f32(0.f);
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            _sum = vaddq_f32(_sum, _p);
            ptr += 4;
        }
        sum = vaddvq_f32(_sum);
        for (; i < size; i++)
        {
            sum += *ptr++;
            //sqsum += ptr[i] * ptr[i];
        }
        float mean = sum / size;
        ptr = ptr0;
        i = 0;
        float32x4_t _sqsum = vdupq_n_f32(0.f);
        float32x4_t _mean = vdupq_n_f32(mean);
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr);
            float32x4_t _tmp = vsubq_f32(_p, _mean);
            _sqsum = vmlaq_f32(_sqsum, _tmp, _tmp);
            ptr += 4;
        }
        sqsum = vaddvq_f32(_sqsum);
        for (; i < size; i++)
        {
            float tmp = *ptr++ - mean;
            sqsum += tmp * tmp;
        }
        float var = sqsum / size;
        //float var = sqsum / size - mean * mean;

        float a;
        float b;
        if (affine)
        {
            float gamma = gamma_data[q];
            float beta = beta_data[q];

            a = (float)(gamma / (sqrtf(var + eps)));
            b = (float)(-mean * a + beta);
        }
        else
        {
            a = (float)(1.f / (sqrtf(var + eps)));
            b = (float)(-mean * a);
        }

        i = 0;
        float32x4_t _a = vdupq_n_f32(a);
        float32x4_t _b = vdupq_n_f32(b);
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _p = vld1q_f32(ptr0);
            _p = vmlaq_f32(_b, _p, _a);
            vst1q_f32(ptr0, _p);
            ptr0 += 4;
        }
        for (; i < size; i++)
        {
            *ptr0 = *ptr0 * a + b;
            ptr0++;
        }
    }
}
