#include <cmath>

void unaryop_cos(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = cosf(src[i]);
    }
}
