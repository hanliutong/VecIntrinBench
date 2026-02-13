#include <cmath>

void unaryop_abs(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = fabsf(src[i]);
    }
}
