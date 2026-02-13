#include <riscv_vector.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

void volk_32fc_deinterleave_32f_x2(float* iBuffer, float* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, complexVector += vl, iBuffer += vl, qBuffer += vl) {
        vl = __riscv_vsetvl_e32m4(n);
        vuint32m4x2_t vc = __riscv_vlseg2e32_v_u32m4x2((const uint32_t*)complexVector, vl);
        vuint32m4_t vr = __riscv_vget_u32m4(vc, 0);
        vuint32m4_t vi = __riscv_vget_u32m4(vc, 1);
        __riscv_vse32((uint32_t*)iBuffer, vr, vl);
        __riscv_vse32((uint32_t*)qBuffer, vi, vl);
    }
}