#include <riscv_vector.h>

void unaryop_square(const float* src, float* dst, int size)
{
    int n = size;
    while (n > 0)
    {
        size_t vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t _p = __riscv_vle32_v_f32m8(src, vl);
        _p = __riscv_vfmul_vv_f32m8(_p, _p, vl);
        __riscv_vse32_v_f32m8(dst, _p, vl);
        src += vl;
        dst += vl;
        n -= vl;
    }
}
