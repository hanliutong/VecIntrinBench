#include "x86_activation.h"

void innerproduct(float* in_data, float* weight_data, float* bias_data, float* out_data, int num_output, int size) 
{

    const int num_input = size;
    const int outw = num_output;
    const float* bias_data_ptr = bias_data;
    const float* weight_data_tm = weight_data;

#if __SSE2__
#if __AVX__
    int remain_outw_start = 0;
    int nn_outw = outw >> 3;
    for (int pp = 0; pp < nn_outw; pp++)
    {
        int p = pp * 8;

        float sums[8] = {0.0f};

        sums[0] = bias_data_ptr[p];
        sums[1] = bias_data_ptr[p + 1];
        sums[2] = bias_data_ptr[p + 2];
        sums[3] = bias_data_ptr[p + 3];
        sums[4] = bias_data_ptr[p + 4];
        sums[5] = bias_data_ptr[p + 5];
        sums[6] = bias_data_ptr[p + 6];
        sums[7] = bias_data_ptr[p + 7];

        const float* w0 = (const float*)weight_data_tm + num_input * p;
        const float* w1 = (const float*)weight_data_tm + num_input * (p + 1);
        const float* w2 = (const float*)weight_data_tm + num_input * (p + 2);
        const float* w3 = (const float*)weight_data_tm + num_input * (p + 3);
        const float* w4 = (const float*)weight_data_tm + num_input * (p + 4);
        const float* w5 = (const float*)weight_data_tm + num_input * (p + 5);
        const float* w6 = (const float*)weight_data_tm + num_input * (p + 6);
        const float* w7 = (const float*)weight_data_tm + num_input * (p + 7);
        const float* m = in_data;

        __m256 _sum0 = _mm256_setzero_ps();
        __m256 _sum1 = _mm256_setzero_ps();
        __m256 _sum2 = _mm256_setzero_ps();
        __m256 _sum3 = _mm256_setzero_ps();
        __m256 _sum4 = _mm256_setzero_ps();
        __m256 _sum5 = _mm256_setzero_ps();
        __m256 _sum6 = _mm256_setzero_ps();
        __m256 _sum7 = _mm256_setzero_ps();

        int i = 0;
        for (; i + 7 < num_input; i += 8)
        {
            __m256 _m = _mm256_loadu_ps(m);

            __m256 _w0 = _mm256_loadu_ps(w0);
            __m256 _w1 = _mm256_loadu_ps(w1);
            __m256 _w2 = _mm256_loadu_ps(w2);
            __m256 _w3 = _mm256_loadu_ps(w3);

            _sum0 = _mm256_comp_fmadd_ps(_m, _w0, _sum0);
            _sum1 = _mm256_comp_fmadd_ps(_m, _w1, _sum1);
            _sum2 = _mm256_comp_fmadd_ps(_m, _w2, _sum2);
            _sum3 = _mm256_comp_fmadd_ps(_m, _w3, _sum3);

            __m256 _w4 = _mm256_loadu_ps(w4);
            __m256 _w5 = _mm256_loadu_ps(w5);
            __m256 _w6 = _mm256_loadu_ps(w6);
            __m256 _w7 = _mm256_loadu_ps(w7);

            _sum4 = _mm256_comp_fmadd_ps(_m, _w4, _sum4);
            _sum5 = _mm256_comp_fmadd_ps(_m, _w5, _sum5);
            _sum6 = _mm256_comp_fmadd_ps(_m, _w6, _sum6);
            _sum7 = _mm256_comp_fmadd_ps(_m, _w7, _sum7);

            m += 8;
            w0 += 8;
            w1 += 8;
            w2 += 8;
            w3 += 8;
            w4 += 8;
            w5 += 8;
            w6 += 8;
            w7 += 8;
        }
        for (; i < num_input; i++)
        {
            sums[0] += *m * *w0;
            sums[1] += *m * *w1;
            sums[2] += *m * *w2;
            sums[3] += *m * *w3;
            sums[4] += *m * *w4;
            sums[5] += *m * *w5;
            sums[6] += *m * *w6;
            sums[7] += *m * *w7;

            m++;
            w0++;
            w1++;
            w2++;
            w3++;
            w4++;
            w5++;
            w6++;
            w7++;
        }

        const __m256 s01 = _mm256_hadd_ps(_sum0, _sum1);
        const __m256 s23 = _mm256_hadd_ps(_sum2, _sum3);
        const __m256 s45 = _mm256_hadd_ps(_sum4, _sum5);
        const __m256 s67 = _mm256_hadd_ps(_sum6, _sum7);
        const __m256 s0123 = _mm256_hadd_ps(s01, s23);
        const __m256 s4556 = _mm256_hadd_ps(s45, s67);

        const __m256 vb0 = _mm256_blend_ps(s0123, s4556, 0xF0);
        const __m256 vb1 = _mm256_permute2f128_ps(s0123, s4556, 0x21);

        __m256 _sums = _mm256_add_ps(vb0, vb1);
        __m256 _sums_f = _mm256_loadu_ps(sums);
        _sums = _mm256_add_ps(_sums_f, _sums);

        float* outptr = out_data;
        _mm256_storeu_ps(outptr + p, _sums);
    }

    remain_outw_start += (nn_outw << 3);
    nn_outw = (outw - remain_outw_start) >> 2;
#else
    int remain_outw_start = 0;
    int nn_outw = outw >> 2;
#endif
    for (int pp = 0; pp < nn_outw; pp++)
    {
        int p = remain_outw_start + (pp * 4);

        float sums[4] = {0.0f};
        sums[0] = bias_data_ptr[p];
        sums[1] = bias_data_ptr[p + 1];
        sums[2] = bias_data_ptr[p + 2];
        sums[3] = bias_data_ptr[p + 3];
        const float* w0 = (const float*)weight_data + num_input * p;
        const float* w1 = (const float*)weight_data + num_input * (p + 1);
        const float* w2 = (const float*)weight_data + num_input * (p + 2);
        const float* w3 = (const float*)weight_data + num_input * (p + 3);
        const float* m = in_data;

        int i = 0;
#if __AVX__
        __m256 _sum0 = _mm256_setzero_ps();
        __m256 _sum1 = _mm256_setzero_ps();
        __m256 _sum2 = _mm256_setzero_ps();
        __m256 _sum3 = _mm256_setzero_ps();
        for (; i + 7 < num_input; i += 8)
        {
            __m256 _m = _mm256_loadu_ps(m);

            __m256 _w0 = _mm256_loadu_ps(w0);
            __m256 _w1 = _mm256_loadu_ps(w1);
            __m256 _w2 = _mm256_loadu_ps(w2);
            __m256 _w3 = _mm256_loadu_ps(w3);

            _sum0 = _mm256_comp_fmadd_ps(_m, _w0, _sum0);
            _sum1 = _mm256_comp_fmadd_ps(_m, _w1, _sum1);
            _sum2 = _mm256_comp_fmadd_ps(_m, _w2, _sum2);
            _sum3 = _mm256_comp_fmadd_ps(_m, _w3, _sum3);

            m += 8;
            w0 += 8;
            w1 += 8;
            w2 += 8;
            w3 += 8;
        }
#endif
        __m128 _sum0l = _mm_setzero_ps();
        __m128 _sum1l = _mm_setzero_ps();
        __m128 _sum2l = _mm_setzero_ps();
        __m128 _sum3l = _mm_setzero_ps();
        for (; i + 3 < num_input; i += 4)
        {
            __m128 _m = _mm_loadu_ps(m);

            __m128 _w0 = _mm_loadu_ps(w0);
            __m128 _w1 = _mm_loadu_ps(w1);
            __m128 _w2 = _mm_loadu_ps(w2);
            __m128 _w3 = _mm_loadu_ps(w3);

            _sum0l = _mm_comp_fmadd_ps(_m, _w0, _sum0l);
            _sum1l = _mm_comp_fmadd_ps(_m, _w1, _sum1l);
            _sum2l = _mm_comp_fmadd_ps(_m, _w2, _sum2l);
            _sum3l = _mm_comp_fmadd_ps(_m, _w3, _sum3l);

            m += 4;
            w0 += 4;
            w1 += 4;
            w2 += 4;
            w3 += 4;
        }
        for (; i < num_input; i++)
        {
            sums[0] += *m * *w0;
            sums[1] += *m * *w1;
            sums[2] += *m * *w2;
            sums[3] += *m * *w3;

            m++;
            w0++;
            w1++;
            w2++;
            w3++;
        }

        __m128 _sums = _mm_loadu_ps(sums);
#if __AVX__
        const __m256 s01 = _mm256_hadd_ps(_sum0, _sum1);  
        const __m256 s23 = _mm256_hadd_ps(_sum2, _sum3);
        const __m256 s0123 = _mm256_hadd_ps(s01, s23);

        _sums = _mm_add_ps(_mm_add_ps(_mm256_extractf128_ps(s0123, 1),
                    _mm256_castps256_ps128(s0123)), _sums);
#endif
        _MM_TRANSPOSE4_PS(_sum0l, _sum1l, _sum2l, _sum3l);
        _sums = _mm_add_ps(_sum0l, _sums);
        _sums = _mm_add_ps(_sum1l, _sums);
        _sums = _mm_add_ps(_sum2l, _sums);
        _sums = _mm_add_ps(_sum3l, _sums);

        float* outptr = out_data;
        _mm_storeu_ps(outptr + p, _sums);
    }

    remain_outw_start += (nn_outw << 2);
#else
    int remain_outw_start = 0;
#endif
    for (int p = remain_outw_start; p < outw; p++)
    {
        float sum = 0.f;

        sum = bias_data_ptr[p];

        const float* w = (const float*)weight_data + num_input * p;
        const float* m = in_data;

        int i = 0;
#if __SSE2__
#if __AVX__
        __m256 _sum = _mm256_setzero_ps();
        for (; i + 7 < num_input; i += 8)
        {
            __m256 _m = _mm256_loadu_ps(m);
            __m256 _w = _mm256_loadu_ps(w);
            _sum = _mm256_comp_fmadd_ps(_m, _w, _sum);

            m += 8;
            w += 8;
        }
#endif
        __m128 _suml = _mm_setzero_ps();
        for (; i + 3 < num_input; i += 4)
        {
            __m128 _m = _mm_loadu_ps(m);
            __m128 _w = _mm_loadu_ps(w);
            _suml = _mm_comp_fmadd_ps(_m, _w, _suml);

            m += 4;
            w += 4;
        }
#endif
        for (; i < num_input; i++)
        {
            sum += *m * *w;
            m++;
            w++;
        }

#if __SSE2__
#if __AVX__
        _suml = _mm_add_ps(_suml, _mm256_extractf128_ps(_sum, 1));
        _suml = _mm_add_ps(_suml, _mm256_castps256_ps128(_sum));
#endif
        sum += _mm_reduce_add_ps(_suml);
#endif
        float* outptr = out_data;
        outptr[p] = sum;
    }

}
