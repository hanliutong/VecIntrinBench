#include <cmath>

void unaryop_round(const float* src, float* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = nearbyintf(src[i]);
    }
}
