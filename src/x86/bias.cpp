#include "x86_activation.h"

void bias(float* data, float* bias_data, int channels, int size) {
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        float bias = bias_data[q];
        int i = 0;
#if __SSE2__
#if __AVX__
        {
            __m256 _bias256 = _mm256_set1_ps(bias);
            for (; i + 7 < size; i += 8)
            {
                __m256 _p = _mm256_loadu_ps(ptr);
                __m256 _outp = _mm256_add_ps(_p, _bias256);
                _mm256_storeu_ps(ptr, _outp);

                ptr += 8;
            }
        }
#endif
        {
            __m128 _bias = _mm_set1_ps(bias);
            for (; i + 3 < size; i += 4)
            {
                __m128 _p = _mm_loadu_ps(ptr);
                __m128 _outp = _mm_add_ps(_p, _bias);
                _mm_storeu_ps(ptr, _outp);
                ptr += 4;
            }
        }
#endif
        for (; i < size; i++)
        {
            *ptr = *ptr + bias;
            ptr++;
        }
    }
}