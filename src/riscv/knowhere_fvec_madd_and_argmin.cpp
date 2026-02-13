#include <riscv_vector.h>
#include <cstddef>

int
fvec_madd_and_argmin(size_t n, const float* a, float bf, const float* b, float* c) {
    size_t offset = 0;
    size_t vlmax = __riscv_vsetvlmax_e32m2();
    float min_val = 1e20f;
    int min_idx = -1;
    int idx_base = 0;
    vfloat32m2_t vbf = __riscv_vfmv_v_f_f32m2(bf, vlmax);
    while (n >= vlmax) {
        size_t vl = vlmax;
        vfloat32m2_t va = __riscv_vle32_v_f32m2(a + offset, vl);
        vfloat32m2_t vb = __riscv_vle32_v_f32m2(b + offset, vl);
        vfloat32m2_t vc = __riscv_vfmacc_vv_f32m2(va, vbf, vb, vl);
        __riscv_vse32_v_f32m2(c + offset, vc, vl);

        vfloat32m1_t vmin = __riscv_vfmv_s_f_f32m1(1e20f, 1);
        vmin = __riscv_vfredmin_vs_f32m2_f32m1(vc, vmin, vl);
        float local_min = __riscv_vfmv_f_s_f32m1_f32(vmin);
        if (local_min < min_val) {
            for (size_t i = 0; i < vl; ++i) {
                float val = c[offset + i];
                if (val < min_val) {
                    min_val = val;
                    min_idx = idx_base + i;
                }
            }
        }
        offset += vl;
        n -= vl;
        idx_base += vl;
    }
    if (n > 0) {
        size_t vl = __riscv_vsetvl_e32m2(n);
        vfloat32m2_t va = __riscv_vle32_v_f32m2(a + offset, vl);
        vfloat32m2_t vb = __riscv_vle32_v_f32m2(b + offset, vl);
        vfloat32m2_t vbf_tail = __riscv_vfmv_v_f_f32m2(bf, vl);
        vfloat32m2_t vc = __riscv_vfmacc_vv_f32m2(va, vbf_tail, vb, vl);
        __riscv_vse32_v_f32m2(c + offset, vc, vl);
        vfloat32m1_t vmin = __riscv_vfmv_s_f_f32m1(1e20f, 1);
        vmin = __riscv_vfredmin_vs_f32m2_f32m1(vc, vmin, vl);
        float local_min = __riscv_vfmv_f_s_f32m1_f32(vmin);
        if (local_min < min_val) {
            for (size_t i = 0; i < vl; ++i) {
                float val = c[offset + i];
                if (val < min_val) {
                    min_val = val;
                    min_idx = idx_base + i;
                }
            }
        }
    }
    return min_idx;
}
