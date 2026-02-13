#include <cmath>

void unaryop_rsqrt(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = 1.f / sqrtf(src[i]);
    }
}
