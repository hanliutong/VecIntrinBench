#include <riscv_vector.h>
#include <stdint.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }

#define RISCV_SHRINK4(OP, TYPE_CHAR, ELEN, V)                            \
    __riscv_##OP(                                                         \
        __riscv_##OP(__riscv_vget_##TYPE_CHAR##ELEN##m1(V, 0),           \
                     __riscv_vget_##TYPE_CHAR##ELEN##m1(V, 1),           \
                     __riscv_vsetvlmax_e##ELEN##m1()),                    \
        __riscv_##OP(__riscv_vget_##TYPE_CHAR##ELEN##m1(V, 2),           \
                     __riscv_vget_##TYPE_CHAR##ELEN##m1(V, 3),           \
                     __riscv_vsetvlmax_e##ELEN##m1()),                    \
        __riscv_vsetvlmax_e##ELEN##m1())

void volk_32fc_32f_dot_prod_32fc(lv_32fc_t* result,
                                  const lv_32fc_t* input,
                                  const float* taps,
                                  unsigned int num_points)
{
    vfloat32m4_t vsumr = __riscv_vfmv_v_f_f32m4(0, __riscv_vsetvlmax_e32m4());
    vfloat32m4_t vsumi = vsumr;
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, input += vl, taps += vl) {
        vl = __riscv_vsetvl_e32m4(n);
        vfloat32m4x2_t va = __riscv_vlseg2e32_v_f32m4x2((const float*)input, vl);
        vfloat32m4_t var = __riscv_vget_f32m4(va, 0), vai = __riscv_vget_f32m4(va, 1);
        vfloat32m4_t vbr = __riscv_vle32_v_f32m4(taps, vl), vbi = vbr;
        vsumr = __riscv_vfmacc_tu(vsumr, var, vbr, vl);
        vsumi = __riscv_vfmacc_tu(vsumi, vai, vbi, vl);
    }
    size_t vl = __riscv_vsetvlmax_e32m1();
    vfloat32m1_t vr = RISCV_SHRINK4(vfadd, f, 32, vsumr);
    vfloat32m1_t vi = RISCV_SHRINK4(vfadd, f, 32, vsumi);
    vfloat32m1_t z = __riscv_vfmv_s_f_f32m1(0, vl);
    *result = lv_cmake(__riscv_vfmv_f(__riscv_vfredusum(vr, z, vl)),
                       __riscv_vfmv_f(__riscv_vfredusum(vi, z, vl)));
}
