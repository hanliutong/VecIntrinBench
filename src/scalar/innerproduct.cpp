void innerproduct(float* in_data, float* weight_data, float* bias_data, float* out_data, int num_output, int size) 
{
    for (int p = 0; p < num_output; p++)
    {
        float sum = bias_data[p];

        const float* w = (const float*)weight_data + size * p;
        const float* m = (const float*)in_data;
        for (int i = 0; i < size; i++)
        {
            sum += m[i] * w[i];
        }
        out_data[p] = sum;
    }
}
