#include <riscv_vector.h>

void flatten(float* data, float* out_data, int size, int channels) 
{
    for (int q = 0; q < channels; q++)
    {
        const float* ptr = data + q * size ;
        float* outptr = out_data + q * size;

        int n = size;
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);

            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
            __riscv_vse32_v_f32m8(outptr, _p, vl);

            ptr += vl;
            outptr += vl;
            n -= vl;
        }
    }
}
