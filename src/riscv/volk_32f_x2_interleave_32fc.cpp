#include <riscv_vector.h>

void volk_32f_x2_interleave_32fc(float* complexVector, const float* iBuffer, const float* qBuffer, unsigned int num_points)
{
    size_t n = num_points;
    float* cPtr = complexVector;
    const float* iPtr = iBuffer;
    const float* qPtr = qBuffer;
    
    for (size_t vl; n > 0; n -= vl, iPtr += vl, qPtr += vl, cPtr += 2*vl) {
        vl = __riscv_vsetvl_e32m4(n);
        vfloat32m4_t vi = __riscv_vle32_v_f32m4(iPtr, vl);
        vfloat32m4_t vq = __riscv_vle32_v_f32m4(qPtr, vl);
        vfloat32m4x2_t v_tuple = __riscv_vcreate_v_f32m4x2(vi, vq);
        __riscv_vsseg2e32_v_f32m4x2(cPtr, v_tuple, vl);
    }
}
