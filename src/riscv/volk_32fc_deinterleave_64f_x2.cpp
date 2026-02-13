#include <riscv_vector.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

void volk_32fc_deinterleave_64f_x2(double* iBuffer, double* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, complexVector += vl, iBuffer += vl, qBuffer += vl) {
        vl = __riscv_vsetvl_e32m4(n);
        vfloat32m4x2_t vc = __riscv_vlseg2e32_v_f32m4x2((const float*)complexVector, vl);
        vfloat32m4_t vr = __riscv_vget_f32m4(vc, 0);
        vfloat32m4_t vi = __riscv_vget_f32m4(vc, 1);
        __riscv_vse64(iBuffer, __riscv_vfwcvt_f(vr, vl), vl);
        __riscv_vse64(qBuffer, __riscv_vfwcvt_f(vi, vl), vl);
    }
}