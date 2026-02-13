#include <riscv_vector.h>
#include <cstddef>

float
fvec_L2sqr(const float* x, const float* y, size_t d) {
    size_t vlmax = __riscv_vsetvlmax_e32m2();
    vfloat32m2_t vacc0 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vacc1 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vacc2 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
    vfloat32m2_t vacc3 = __riscv_vfmv_v_f_f32m2(0.0f, vlmax);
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
        vfloat32m2_t vtmp0 = __riscv_vfsub_vv_f32m2(vx0, vy0, vl);
        vfloat32m2_t vtmp1 = __riscv_vfsub_vv_f32m2(vx1, vy1, vl);
        vfloat32m2_t vtmp2 = __riscv_vfsub_vv_f32m2(vx2, vy2, vl);
        vfloat32m2_t vtmp3 = __riscv_vfsub_vv_f32m2(vx3, vy3, vl);
        vacc0 = __riscv_vfmacc_vv_f32m2_tu(vacc0, vtmp0, vtmp0, vl);
        vacc1 = __riscv_vfmacc_vv_f32m2_tu(vacc1, vtmp1, vtmp1, vl);
        vacc2 = __riscv_vfmacc_vv_f32m2_tu(vacc2, vtmp2, vtmp2, vl);
        vacc3 = __riscv_vfmacc_vv_f32m2_tu(vacc3, vtmp3, vtmp3, vl);
        offset += 4 * vl;
        d -= 4 * vl;
    }
    vacc0 = __riscv_vfadd_vv_f32m2(vacc0, vacc1, vlmax);
    vacc2 = __riscv_vfadd_vv_f32m2(vacc2, vacc3, vlmax);
    vacc0 = __riscv_vfadd_vv_f32m2(vacc0, vacc2, vlmax);
    while (d > 0) {
        size_t vl = __riscv_vsetvl_e32m2(d);
        vfloat32m2_t vx = __riscv_vle32_v_f32m2(x + offset, vl);
        vfloat32m2_t vy = __riscv_vle32_v_f32m2(y + offset, vl);
        vfloat32m2_t vtmp = __riscv_vfsub_vv_f32m2(vx, vy, vl);
        vacc0 = __riscv_vfmacc_vv_f32m2_tu(vacc0, vtmp, vtmp, vl);
        offset += vl;
        d -= vl;
    }
    vfloat32m1_t sum_scalar = __riscv_vfmv_s_f_f32m1(0.0f, 1);
    sum_scalar = __riscv_vfredusum_vs_f32m2_f32m1(vacc0, sum_scalar, vlmax);
    return __riscv_vfmv_f_s_f32m1_f32(sum_scalar);
}
