#include <arm_neon.h>

void flatten(float* data, float* out_data, int size, int channels) 
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size ;
        float* outptr = out_data + q * size;

        int i = 0;
        for (; i + 3 < size; i += 4)
        {
            float32x4_t _v = vld1q_f32(ptr);
            vst1q_f32(outptr, _v);
            ptr += 4;
            outptr += 4;
        }
        for (; i < size; i++)
        {
            *outptr++ = *ptr++;
        }
    }
}