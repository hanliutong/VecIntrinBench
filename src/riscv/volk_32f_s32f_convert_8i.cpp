#include <riscv_vector.h>
#include <cstdint>

void volk_32f_s32f_convert_8i(int8_t* outputVector,
                              const float* inputVector,
                              const float scalar,
                              unsigned int num_points)
{
    size_t n = num_points;
    for (size_t vl; n > 0; n -= vl, inputVector += vl, outputVector += vl) {
        vl = __riscv_vsetvl_e32m8(n);
        vfloat32m8_t v = __riscv_vle32_v_f32m8(inputVector, vl);
        vint16m4_t vi = __riscv_vfncvt_x(__riscv_vfmul(v, scalar, vl), vl);
        __riscv_vse8(outputVector, __riscv_vnclip(vi, 0, 0, vl), vl);
    }
}
