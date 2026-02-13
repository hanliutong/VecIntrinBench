#include <cmath>

void unaryop_ceil(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = ceilf(src[i]);
    }
}
