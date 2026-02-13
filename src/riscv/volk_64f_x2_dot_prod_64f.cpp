#include <riscv_vector.h>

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

void volk_64f_x2_dot_prod_64f(double* result, const double* input, const double* taps, unsigned int num_points)
{
    vfloat64m8_t vsum = __riscv_vfmv_v_f_f64m8(0, __riscv_vsetvlmax_e64m8());
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, input += vl, taps += vl) {
        vl = __riscv_vsetvl_e64m8(n);
        vfloat64m8_t v0 = __riscv_vle64_v_f64m8(input, vl);
        vfloat64m8_t v1 = __riscv_vle64_v_f64m8(taps, vl);
        vsum = __riscv_vfmacc_tu(vsum, v0, v1, vl);
    }
    size_t vl = __riscv_vsetvlmax_e64m1();
    vfloat64m1_t v = RISCV_SHRINK8(vfadd, f, 64, vsum);
    v = __riscv_vfredusum(v, __riscv_vfmv_s_f_f64m1(0, vl), vl);
    *result = __riscv_vfmv_f(v);
}
