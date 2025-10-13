void batchnorm(float* data, float* a_data, float* b_data, int channels, int h, int w)
{
    
    if (channels == 1 && h == 1)
    {
        float* ptr = data;
        for (int i = 0; i < w; i++)
        {
            ptr[i] = b_data[i] * ptr[i] + a_data[i];
        }
    }

    else if (channels == 1)
    {
        for (int i = 0; i < h; i++)
        {
            float* ptr = data + i * w;
            float a = a_data[i];
            float b = b_data[i];
            for (int j = 0; j < w; j++)
            {
                ptr[j] = b * ptr[j] + a;
            }
        }
    }

    else
    {
        int size = w * h;
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data + q * size;
            float a = a_data[q];
            float b = b_data[q];

            for (int i = 0; i < size; i++)
            {
                ptr[i] = b * ptr[i] + a;
            }
        }
    }
}