#include <cmath>

void unaryop_sqrt(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = sqrtf(src[i]);
    }
}
