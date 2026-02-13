#include <cmath>
#include <float.h>

static void softmax(float* _ptr, int size)
{
    float max = -FLT_MAX;
    {
        const float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            max = std::max(max, *ptr++);
        }
    }

    float sum = 0.f;
    {
        float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            *ptr = expf(*ptr - max);
            sum += *ptr;
            ptr++;
        }
    }

    {
        float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            *ptr++ /= sum;
        }
    }
}

static void softmax(float* _ptr, int size, int stride)
{
    float max = -FLT_MAX;
    {
        const float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            max = std::max(max, *ptr);
            ptr += stride;
        }
    }

    float sum = 0.f;
    {
        float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            *ptr = expf(*ptr - max);
            sum += *ptr;
            ptr += stride;
        }
    }

    {
        float* ptr = _ptr;
        for (int i = 0; i < size; i++)
        {
            *ptr /= sum;
            ptr += stride;
        }
    }
}

void softmax(float* data, int w, int h, int channels, int d, int positive_axis) 
{

    if (channels == 1 && h == 1 && d == 1)    {
        float* ptr = data;

        softmax(ptr, w);
    }

    else if (channels == 1 && d == 1 && positive_axis == 0)
    {
        for (int i = 0; i < w; i++)
        {
            float* ptr = data + i;
            softmax(ptr, h, w);
        }
    }

    else if (channels == 1 && d == 1 && positive_axis == 1)
    {
        for (int i = 0; i < h; i++)
        {
            float* ptr = data + i * w;
            softmax(ptr, w);
        }
    }

    else if (d == 1 && positive_axis == 0)
    {
        const int size = w * h;
        for (int i = 0; i < size; i++)
        {
            float* ptr = data + i;

            softmax(ptr, channels, size);
        }
    }

    else if (d == 1 && positive_axis == 1)
    {
        const int size = w * h;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < w; i++)
            {
                softmax(ptr, h, w);
                ptr += 1;
            }
        }
    }

    else if (d == 1 && positive_axis == 2)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * w * h;
            for (int i = 0; i < h; i++)
            {
                softmax(ptr, w);
                ptr += w;
            }
        }
    }

    else if (positive_axis == 0)
    {
        const int size = w * h * d;
        for (int i = 0; i < size; i++)
        {
            float* ptr = data + i;
            softmax(ptr, channels, size);
        }
    }

    else if (positive_axis == 1)
    {        
        const int size = w * h * d;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            for (int i = 0; i < w * h; i++)
            {
                softmax(ptr, d, w * h);
                ptr += 1;
            }
        }
    }

    else if (positive_axis == 2)
    {
        for (int q = 0; q < channels; q++)
        {
            for (int i = 0; i < d; i++)
            {
                float* ptr = data + (q*d+i) * h * w;
                for (int j = 0; j < w; j++)
                {
                    softmax(ptr, h, w);
                    ptr += 1;
                }
            }
        }
    }

    else if (positive_axis == 3)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * d * w * h;
            for (int i = 0; i < d; i++)
            {
                for (int j = 0; j < h; j++)
                {
                    softmax(ptr, w);
                    ptr += w;
                }
            }
        }
    }
}