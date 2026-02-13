#include <cmath>

void unaryop_log(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = logf(src[i]);
    }
}
