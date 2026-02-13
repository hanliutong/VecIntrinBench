#include <cmath>

void unaryop_trunc(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = truncf(src[i]);
    }
}
