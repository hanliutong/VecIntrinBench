#include <cmath>

void mish(float* data, int channels, int size) 
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        for (int i = 0; i < size; i++)
        {
            const float MISH_THRESHOLD = 20;
            float x = ptr[i], y;
            if (x > MISH_THRESHOLD)
                y = x;
            else if (x < -MISH_THRESHOLD)
                y = expf(x);
            else
                y = logf(expf(x) + 1);
            ptr[i] = x * tanhf(y);
        }
    }
}