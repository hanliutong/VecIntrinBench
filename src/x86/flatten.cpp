#include "x86_activation.h"

void flatten(float* data, float* out_data, int size, int channels) 
{
    for (int q = 0; q < channels; q++)
    {
        const float* ptr = data + q * size ;
        float* outptr = out_data + q * size;

        int i = 0;
#if __AVX__
        for (; i + 7 < size; i += 8)
        {
            __m256 _v = _mm256_loadu_ps(ptr);
            _mm256_storeu_ps(outptr, _v);
            ptr += 8;
            outptr += 8;
        }
#endif
        for (; i < size; i++)
        {
            *outptr++ = *ptr++;
        }
    }
}