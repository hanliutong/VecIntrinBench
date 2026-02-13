#include <riscv_vector.h>
#include <climits>
#include <cfloat>

#define RISCV_SHRINK4(op, T, S, v)                           \
    __riscv_##op(__riscv_##op(__riscv_vget_##T##S##m1(v, 0), \
                              __riscv_vget_##T##S##m1(v, 1), \
                              __riscv_vsetvlmax_e##S##m1()), \
                 __riscv_##op(__riscv_vget_##T##S##m1(v, 2), \
                              __riscv_vget_##T##S##m1(v, 3), \
                              __riscv_vsetvlmax_e##S##m1()), \
                 __riscv_vsetvlmax_e##S##m1())

#define RISCV_SHRINK8(op, T, S, v)                                        \
    __riscv_##op(__riscv_##op(__riscv_##op(__riscv_vget_##T##S##m1(v, 0), \
                                           __riscv_vget_##T##S##m1(v, 1), \
                                           __riscv_vsetvlmax_e##S##m1()), \
                              __riscv_##op(__riscv_vget_##T##S##m1(v, 2), \
                                           __riscv_vget_##T##S##m1(v, 3), \
                                           __riscv_vsetvlmax_e##S##m1()), \
                              __riscv_vsetvlmax_e##S##m1()),              \
                 __riscv_##op(__riscv_##op(__riscv_vget_##T##S##m1(v, 4), \
                                           __riscv_vget_##T##S##m1(v, 5), \
                                           __riscv_vsetvlmax_e##S##m1()), \
                              __riscv_##op(__riscv_vget_##T##S##m1(v, 6), \
                                           __riscv_vget_##T##S##m1(v, 7), \
                                           __riscv_vsetvlmax_e##S##m1()), \
                              __riscv_vsetvlmax_e##S##m1()),              \
                 __riscv_vsetvlmax_e##S##m1())

void volk_32f_index_max_16u(uint16_t* target, const float* src0, uint32_t num_points)
{
    vfloat32m8_t vmax = __riscv_vfmv_v_f_f32m8(-FLT_MAX, __riscv_vsetvlmax_e32m8());
    vuint16m4_t vmaxi = __riscv_vmv_v_x_u16m4(0, __riscv_vsetvlmax_e16m4());
    vuint16m4_t vidx = __riscv_vid_v_u16m4(__riscv_vsetvlmax_e16m4());
    size_t n = (num_points > USHRT_MAX) ? USHRT_MAX : num_points;
    for (size_t vl; n > 0; n -= vl, src0 += vl) {
        vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t v = __riscv_vle32_v_f32m8(src0, vl);
        vbool4_t m = __riscv_vmfgt(v, vmax, vl);
        vmax = __riscv_vfmax_tu(vmax, vmax, v, vl);
        vmaxi = __riscv_vmerge_tu(vmaxi, vmaxi, vidx, m, vl);
        vidx = __riscv_vadd(vidx, vl, __riscv_vsetvlmax_e16m4());
    }
    size_t vl = __riscv_vsetvlmax_e32m8();
    float max = __riscv_vfmv_f(__riscv_vfredmax(RISCV_SHRINK8(vfmax, f, 32, vmax),
                                                __riscv_vfmv_v_f_f32m1(-FLT_MAX, 1),
                                                __riscv_vsetvlmax_e32m1()));
    // Find lanes with max value, set others to UINT16_MAX
    vbool4_t m = __riscv_vmfeq(vmax, max, vl);
    vuint16m4_t idx_masked = __riscv_vmerge(
        __riscv_vmv_v_x_u16m4(UINT16_MAX, __riscv_vsetvlmax_e16m4()), vmaxi, m, vl);
    // Find minimum index among lanes with max value
    *target = __riscv_vmv_x(__riscv_vredminu(RISCV_SHRINK4(vminu, u, 16, idx_masked),
                                             __riscv_vmv_v_x_u16m1(UINT16_MAX, 1),
                                             __riscv_vsetvlmax_e16m1()));
}