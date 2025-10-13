#include <arm_neon.h>

void innerproduct(float* in_data, float* weight_data, float* bias_data, float* out_data, int num_output, int size) 
{
    const float* weight_data_ptr = weight_data;

    int nn_num_output = num_output >> 2;
    int remain_num_output_start = nn_num_output << 2;
    for (int pp = 0; pp < nn_num_output; pp++)
    {
        int p = pp * 4;

        float sum0 = 0.f;
        float sum1 = 0.f;
        float sum2 = 0.f;
        float sum3 = 0.f;

        sum0 = bias_data[p];
        sum1 = bias_data[p + 1];
        sum2 = bias_data[p + 2];
        sum3 = bias_data[p + 3];

        const float* w0 = weight_data_ptr + size * p;
        const float* w1 = weight_data_ptr + size * (p + 1);
        const float* w2 = weight_data_ptr + size * (p + 2);
        const float* w3 = weight_data_ptr + size * (p + 3);

        const float* m = in_data;

        int i = 0;
        float32x4_t _sum0 = vdupq_n_f32(0.f);
        float32x4_t _sum1 = vdupq_n_f32(0.f);
        float32x4_t _sum2 = vdupq_n_f32(0.f);
        float32x4_t _sum3 = vdupq_n_f32(0.f);
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _val = vld1q_f32(m);

            float32x4_t _w0 = vld1q_f32(w0);
            float32x4_t _w1 = vld1q_f32(w1);
            float32x4_t _w2 = vld1q_f32(w2);
            float32x4_t _w3 = vld1q_f32(w3);

            _sum0 = vmlaq_f32(_sum0, _val, _w0);
            _sum1 = vmlaq_f32(_sum1, _val, _w1);
            _sum2 = vmlaq_f32(_sum2, _val, _w2);
            _sum3 = vmlaq_f32(_sum3, _val, _w3);

            m += 4;
            w0 += 4;
            w1 += 4;
            w2 += 4;
            w3 += 4;
        }

        float32x2_t _sum0ss = vadd_f32(vget_low_f32(_sum0), vget_high_f32(_sum0));
        float32x2_t _sum1ss = vadd_f32(vget_low_f32(_sum1), vget_high_f32(_sum1));
        float32x2_t _sum2ss = vadd_f32(vget_low_f32(_sum2), vget_high_f32(_sum2));
        float32x2_t _sum3ss = vadd_f32(vget_low_f32(_sum3), vget_high_f32(_sum3));

        float32x2_t _sum01ss = vpadd_f32(_sum0ss, _sum1ss);
        float32x2_t _sum23ss = vpadd_f32(_sum2ss, _sum3ss);

        sum0 += vget_lane_f32(_sum01ss, 0);
        sum1 += vget_lane_f32(_sum01ss, 1);
        sum2 += vget_lane_f32(_sum23ss, 0);
        sum3 += vget_lane_f32(_sum23ss, 1);
        for (; i < size; i++)
        {
            sum0 += *m * *w0;
            sum1 += *m * *w1;
            sum2 += *m * *w2;
            sum3 += *m * *w3;

            m++;
            w0++;
            w1++;
            w2++;
            w3++;
        }
        out_data[p] = sum0;
        out_data[p + 1] = sum1;
        out_data[p + 2] = sum2;
        out_data[p + 3] = sum3;
    }

    for (int p = remain_num_output_start; p < num_output; p++)
    {
        float sum = 0.f;
        sum = bias_data[p];
        const float* w = weight_data_ptr + size * p;
        const float* m = in_data;
        int i = 0;
        float32x4_t _sum = vdupq_n_f32(0.f);
        float32x4_t _sum2 = vdupq_n_f32(0.f);
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _val = vld1q_f32(m);
            float32x4_t _w = vld1q_f32(w);
            _sum = vmlaq_f32(_sum, _val, _w);
            m += 4;
            w += 4;
        }

        _sum = vaddq_f32(_sum, _sum2);
#if __aarch64__
        sum += vaddvq_f32(_sum);
#else
        float32x2_t _sumss = vadd_f32(vget_low_f32(_sum), vget_high_f32(_sum));
        _sumss = vpadd_f32(_sumss, _sumss);
        sum += vget_lane_f32(_sumss, 0);
#endif        for (; i < size; i++)
        {
            sum += *m * *w;
            m++;
            w++;
        }
        out_data[p] = sum;
    }
}