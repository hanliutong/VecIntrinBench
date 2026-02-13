#include <cmath>

void unaryop_floor(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = floorf(src[i]);
    }
}
