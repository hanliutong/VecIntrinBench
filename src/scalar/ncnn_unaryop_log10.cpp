#include <cmath>

void unaryop_log10(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = log10f(src[i]);
    }
}
