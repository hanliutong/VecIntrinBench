#include <riscv_vector.h>

void unaryop_floor(const float* src, float* dst, int size)
{
    int n = size;
    while (n > 0)
    {
        size_t vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t _p = __riscv_vle32_v_f32m8(src, vl);
        _p = __riscv_vfcvt_f_x_v_f32m8(__riscv_vfcvt_x_f_v_i32m8_rm(_p, __RISCV_FRM_RDN, vl), vl);
        __riscv_vse32_v_f32m8(dst, _p, vl);
        src += vl;
        dst += vl;
        n -= vl;
    }
}
