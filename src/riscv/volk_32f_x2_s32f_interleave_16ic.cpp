#include <riscv_vector.h>
#include <cstdint>

void volk_32f_x2_s32f_interleave_16ic(int16_t* complexVector, const float* iBuffer, const float* qBuffer, const float scalar, unsigned int num_points)
{
    size_t n = num_points;
    int16_t* cPtr = complexVector;
    const float* iPtr = iBuffer;
    const float* qPtr = qBuffer;

    for (size_t vl; n > 0; n -= vl, cPtr += 2*vl, iPtr += vl, qPtr += vl) {
        vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t vrf = __riscv_vle32_v_f32m8(iPtr, vl);
        vfloat32m8_t vif = __riscv_vle32_v_f32m8(qPtr, vl);
        vint16m4_t vri = __riscv_vfncvt_x(__riscv_vfmul(vrf, scalar, vl), vl);
        vint16m4_t vii = __riscv_vfncvt_x(__riscv_vfmul(vif, scalar, vl), vl);
        __riscv_vsseg2e16(
            (int16_t*)cPtr, __riscv_vcreate_v_i16m4x2(vri, vii), vl);
    }
}
