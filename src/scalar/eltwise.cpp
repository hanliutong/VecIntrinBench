#include <vector>

#define Operation_PROD 0
#define Operation_SUM 1
#define Operation_MAX 2

using namespace std;
void eltwise(vector<float*> data_vec, float* out_data, int channels, int size, int op_type, float* alpha) 
{
    if (op_type == Operation_PROD)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;
            for (int i = 0; i < size; i++)
            {
                outptr[i] = ptr[i] * ptr1[i];
            }
            
        }

        for (int b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                for (int i = 0; i < size; i++)
                {
                    outptr[i] *= ptr[i];
                }
            }
        }
    }
    else if (op_type == Operation_SUM)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;

            for (int i = 0; i < size; i++)
            {
                outptr[i] = ptr[i] * alpha[0] + ptr1[i] * alpha[1];
            }
        }

        for (int b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                for (int i = 0; i < size; i++)
                {
                    outptr[i] += ptr[i] * alpha[b];
                }
            }
        }
    }
    else if (op_type == Operation_MAX)
    {
        for (int q = 0; q < channels; q++)
        {
            float* ptr = data_vec[0] + q * size;
            float* ptr1 = data_vec[1] + q * size;
            float* outptr = out_data + q * size;
            for (int i = 0; i < size; i++)
            {
                outptr[i] = std::max(ptr[i], ptr1[i]);
            }
        }

        for (int b = 2; b < data_vec.size(); b++)
        {
            for (int q = 0; q < channels; q++)
            {
                float* ptr = data_vec[b] + q * size;            
                float* outptr = out_data + q * size;
                for (int i = 0; i < size; i++)
                {
                    outptr[i] = std::max(outptr[i], ptr[i]);
                }
            }
        }
    }
}