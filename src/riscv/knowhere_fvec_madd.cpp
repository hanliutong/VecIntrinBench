#include <riscv_vector.h>
#include <cstddef>

void
fvec_madd(size_t n, const float* a, float bf, const float* b, float* c) {
    size_t offset = 0;
    size_t vlmax = __riscv_vsetvlmax_e32m2();
    vfloat32m2_t vbf = __riscv_vfmv_v_f_f32m2(bf, vlmax);
    while (n >= vlmax) {
        size_t vl = vlmax;
        vfloat32m2_t va = __riscv_vle32_v_f32m2(a + offset, vl);
        vfloat32m2_t vb = __riscv_vle32_v_f32m2(b + offset, vl);
        vfloat32m2_t vc = __riscv_vfmacc_vv_f32m2(va, vbf, vb, vl);
        __riscv_vse32_v_f32m2(c + offset, vc, vl);
        offset += vl;
        n -= vl;
    }
    if (n > 0) {
        size_t vl = __riscv_vsetvl_e32m2(n);
        vfloat32m2_t va = __riscv_vle32_v_f32m2(a + offset, vl);
        vfloat32m2_t vb = __riscv_vle32_v_f32m2(b + offset, vl);
        vfloat32m2_t vbf_tail = __riscv_vfmv_v_f_f32m2(bf, vl);
        vfloat32m2_t vc = __riscv_vfmacc_vv_f32m2(va, vbf_tail, vb, vl);
        __riscv_vse32_v_f32m2(c + offset, vc, vl);
    }
}
