#include <cmath>

void unaryop_exp(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = expf(src[i]);
    }
}
