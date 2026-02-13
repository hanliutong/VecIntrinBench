#include <riscv_vector.h>
#include <cstddef>

float
fvec_Linf(const float* x, const float* y, size_t d) {
    size_t vlmax = __riscv_vsetvlmax_e32m2();
    vfloat32m2_t vmax0 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vmax1 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vmax2 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vmax3 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    size_t offset = 0;
    while (d >= 4 * vlmax) {
        size_t vl = vlmax;
        vfloat32m2_t vx0 = __riscv_vle32_v_f32m2(x + offset, vl);
        vfloat32m2_t vy0 = __riscv_vle32_v_f32m2(y + offset, vl);
        vfloat32m2_t vx1 = __riscv_vle32_v_f32m2(x + offset + vl, vl);
        vfloat32m2_t vy1 = __riscv_vle32_v_f32m2(y + offset + vl, vl);
        vfloat32m2_t vx2 = __riscv_vle32_v_f32m2(x + offset + 2 * vl, vl);
        vfloat32m2_t vy2 = __riscv_vle32_v_f32m2(y + offset + 2 * vl, vl);
        vfloat32m2_t vx3 = __riscv_vle32_v_f32m2(x + offset + 3 * vl, vl);
        vfloat32m2_t vy3 = __riscv_vle32_v_f32m2(y + offset + 3 * vl, vl);
        vfloat32m2_t vtmp0 = __riscv_vfabs_v_f32m2(__riscv_vfsub_vv_f32m2(vx0, vy0, vl), vl);
        vfloat32m2_t vtmp1 = __riscv_vfabs_v_f32m2(__riscv_vfsub_vv_f32m2(vx1, vy1, vl), vl);
        vfloat32m2_t vtmp2 = __riscv_vfabs_v_f32m2(__riscv_vfsub_vv_f32m2(vx2, vy2, vl), vl);
        vfloat32m2_t vtmp3 = __riscv_vfabs_v_f32m2(__riscv_vfsub_vv_f32m2(vx3, vy3, vl), vl);
        vmax0 = __riscv_vfmax_vv_f32m2(vmax0, vtmp0, vl);
        vmax1 = __riscv_vfmax_vv_f32m2(vmax1, vtmp1, vl);
        vmax2 = __riscv_vfmax_vv_f32m2(vmax2, vtmp2, vl);
        vmax3 = __riscv_vfmax_vv_f32m2(vmax3, vtmp3, vl);
        offset += 4 * vl;
        d -= 4 * vl;
    }
    vmax0 = __riscv_vfmax_vv_f32m2(vmax0, vmax1, vlmax);
    vmax2 = __riscv_vfmax_vv_f32m2(vmax2, vmax3, vlmax);
    vmax0 = __riscv_vfmax_vv_f32m2(vmax0, vmax2, vlmax);
    while (d > 0) {
        size_t vl = __riscv_vsetvl_e32m2(d);
        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x + offset, vl);
        vfloat32m2_t vy = __riscv_vle32_v_f32m2(y + offset, vl);
        vfloat32m2_t vtmp = __riscv_vfabs_v_f32m2(__riscv_vfsub_vv_f32m2(vx, vy, vl), vl);
        vmax0 = __riscv_vfmax_vv_f32m2(vmax0, vtmp, vl);
        offset += vl;
        d -= vl;
    }
    vfloat32m1_t max_scalar = __riscv_vfmv_s_f_f32m1(0.0f, 1);
    max_scalar = __riscv_vfredmax_vs_f32m2_f32m1(vmax0, max_scalar, vlmax);
    return __riscv_vfmv_f_s_f32m1_f32(max_scalar);
}
