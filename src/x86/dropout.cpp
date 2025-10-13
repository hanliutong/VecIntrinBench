#include "x86_activation.h"

void dropout(float* data, int channels, int size, float scale) {

    if (scale == 1.f)
    {
        return;
    }
#if __SSE2__
#if __AVX__
    if (size % 8 == 0) {
        __m256 _scale = _mm256_set1_ps(scale);
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < size; i += 8)
            {
                __m256 _p = _mm256_loadu_ps(ptr);
                _p = _mm256_mul_ps(_p, _scale);
                _mm256_storeu_ps(ptr, _p);
                ptr += 8;
            }
        }
        return;
    }
#endif
    if (size % 4 == 0) {
        __m128 _scale = _mm_set1_ps(scale);
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < size; i+=4)
            {
                __m128 _p = _mm_loadu_ps(ptr);
                _p = _mm_mul_ps(_p, _scale);
                _mm_storeu_ps(ptr, _p);
                ptr += 4;
            }
        }
        return;
    }
#endif
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        for (int i = 0; i < size; i++)
        {
            ptr[i] = ptr[i] * scale;
        }
    }
}
