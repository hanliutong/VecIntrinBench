#include "x86_activation.h"

void prelu(float* data, float* slope_data, int channels, int size, int num_slope)
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        int i = 0;

        float slope = num_slope > 1 ? slope_data[q] : slope_data[0];
#if __SSE2__
        __m128 _slope128 = _mm_set1_ps(slope);
#if __AVX__
        __m256 _slope256 = combine4x2_ps(_slope128, _slope128);
#if __AVX512F__
        __m512 _slope512 = combine8x2_ps(_slope256, _slope256);

        for (; i + 15 < size; i += 16)
        {
            __m512 _p512 = _mm512_loadu_ps(ptr);
            _mm512_storeu_ps(ptr, prelu_avx512(_p512, _slope512));
            ptr += 16;
        }
#endif
        for (; i + 7 < size; i += 8)
        {
            __m256 _p256 = _mm256_loadu_ps(ptr);
            _mm256_storeu_ps(ptr, prelu_avx(_p256, _slope256));
            ptr += 8;
        }
#endif
        for (; i + 3 < size; i += 4)
        {
            __m128 _p128 = _mm_loadu_ps(ptr);
            _mm_storeu_ps(ptr, prelu_sse(_p128, _slope128));
            ptr += 4;
        }
#endif
        for (; i < size; i++)
        {
            if (*ptr < 0)
                *ptr *= slope;
            ptr++;
        }
    }
}