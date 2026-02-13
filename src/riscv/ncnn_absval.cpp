#include <riscv_vector.h>

static inline vfloat32m8_t __riscv_vfabs_v_f32m8_absval(vfloat32m8_t op1, size_t vl)
{
    return __riscv_vfsgnjx_vv_f32m8(op1, op1, vl);
}

void absval(float* data, int channels, int size) 
{
    for (int q = 0; q < channels; q++)
    {
        float* ptr = data + q * size;
        int n = size;
        while (n > 0)
        {
            size_t vl = __riscv_vsetvl_e32m8(n);

            vfloat32m8_t _p = __riscv_vle32_v_f32m8(ptr, vl);
            _p = __riscv_vfabs_v_f32m8_absval(_p, vl);
            __riscv_vse32_v_f32m8(ptr, _p, vl);

            ptr += vl;
            n -= vl;
        }
    }
}
