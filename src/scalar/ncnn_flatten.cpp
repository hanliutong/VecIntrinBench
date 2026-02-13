#include <string.h>
void flatten(float* data, float* out_data, int size, int channels) 
{
    for (int q = 0; q < channels; q++)
    {
        const unsigned char* ptr = (unsigned char*)data + q * size * sizeof(float);
        unsigned char* outptr = (unsigned char*)out_data + q * size * sizeof(float);
        memcpy(outptr, ptr, size * sizeof(float));
    }
}
