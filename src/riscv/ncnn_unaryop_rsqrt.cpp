#include <riscv_vector.h>

void unaryop_rsqrt(const float* src, float* dst, int size)
{
    int n = size;
    while (n > 0)
    {
        size_t vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t _p = __riscv_vle32_v_f32m8(src, vl);
        vfloat32m8_t _reciprocal = __riscv_vfrsqrt7_v_f32m8(_p, vl);
        _reciprocal = __riscv_vfmul_vv_f32m8(__riscv_vfrsub_vf_f32m8(__riscv_vfmul_vv_f32m8(__riscv_vfmul_vf_f32m8(_p, 0.5f, vl), __riscv_vfmul_vv_f32m8(_reciprocal, _reciprocal, vl), vl), 1.5f, vl), _reciprocal, vl);
        __riscv_vse32_v_f32m8(dst, _reciprocal, vl);
        src += vl;
        dst += vl;
        n -= vl;
    }
}
