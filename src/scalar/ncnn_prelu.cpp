
void prelu(float* data, float* slope_data, int channels, int size, int num_slope)
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        float slope = num_slope > 1 ? slope_data[q] : slope_data[0];

        for (int i = 0; i < size; i++)
        {
            if (ptr[i] < 0)
                ptr[i] *= slope;
        }
    }
}
