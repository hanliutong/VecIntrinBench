#include <riscv_vector.h>

void volk_32f_invsqrt_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, aVector += vl, cVector += vl) {
        vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t a = __riscv_vle32_v_f32m8(aVector, vl);
        vfloat32m8_t half = __riscv_vfmv_v_f_f32m8(0.5f, vl);
        vfloat32m8_t three_halfs = __riscv_vfmv_v_f_f32m8(1.5f, vl);

        vfloat32m8_t x0 = __riscv_vfrsqrt7(a, vl);

        vfloat32m8_t half_a = __riscv_vfmul(half, a, vl);
        vfloat32m8_t x1 = __riscv_vfmul(
            x0, __riscv_vfnmsac(three_halfs, half_a, __riscv_vfmul(x0, x0, vl), vl), vl);
        x1 = __riscv_vfmul(
            x1, __riscv_vfnmsac(three_halfs, half_a, __riscv_vfmul(x1, x1, vl), vl), vl);

        vuint32m8_t a_bits = __riscv_vreinterpret_v_f32m8_u32m8(a);
        vbool4_t zero_mask = __riscv_vmseq_vx_u32m8_b4(a_bits, 0x00000000, vl);
        vbool4_t inf_mask = __riscv_vmseq_vx_u32m8_b4(a_bits, 0x7F800000, vl);
        vbool4_t special_mask = __riscv_vmor_mm_b4(zero_mask, inf_mask, vl);
        vfloat32m8_t result = __riscv_vmerge_vvm_f32m8(x1, x0, special_mask, vl);

        __riscv_vse32(cVector, result, vl);
    }
}
