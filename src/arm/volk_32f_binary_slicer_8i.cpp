#include <arm_neon.h>
#include <cstdint>

void volk_32f_binary_slicer_8i(int8_t* cVector, const float* aVector, unsigned int num_points)
{
    int8_t* cPtr = cVector;
    const float* aPtr = aVector;
    unsigned int number = 0;
    unsigned int n16points = num_points / 16;

    float32x4x2_t input_val0, input_val1;
    float32x4_t zero_val;
    uint32x4x2_t res0_u32, res1_u32;
    uint16x4x2_t res0_u16x4, res1_u16x4;
    uint16x8x2_t res_u16x8;
    uint8x8x2_t res_u8;
    uint8x8_t one;

    zero_val = vdupq_n_f32(0.0);
    one = vdup_n_u8(0x01);

    for (number = 0; number < n16points; number++) {
        input_val0 = vld2q_f32(aPtr);
        input_val1 = vld2q_f32(aPtr + 8);

        res0_u32.val[0] = vcgeq_f32(input_val0.val[0], zero_val);
        res0_u32.val[1] = vcgeq_f32(input_val0.val[1], zero_val);
        res1_u32.val[0] = vcgeq_f32(input_val1.val[0], zero_val);
        res1_u32.val[1] = vcgeq_f32(input_val1.val[1], zero_val);

        res0_u16x4.val[0] = vmovn_u32(res0_u32.val[0]);
        res0_u16x4.val[1] = vmovn_u32(res0_u32.val[1]);
        res1_u16x4.val[0] = vmovn_u32(res1_u32.val[0]);
        res1_u16x4.val[1] = vmovn_u32(res1_u32.val[1]);

        res_u16x8.val[0] = vcombine_u16(res0_u16x4.val[0], res1_u16x4.val[0]);
        res_u16x8.val[1] = vcombine_u16(res0_u16x4.val[1], res1_u16x4.val[1]);

        res_u8.val[0] = vmovn_u16(res_u16x8.val[0]);
        res_u8.val[1] = vmovn_u16(res_u16x8.val[1]);

        res_u8.val[0] = vand_u8(one, res_u8.val[0]);
        res_u8.val[1] = vand_u8(one, res_u8.val[1]);

        vst2_u8((unsigned char*)cPtr, res_u8);
        cPtr += 16;
        aPtr += 16;
    }

    for (number = n16points * 16; number < num_points; number++) {
        if (*aPtr++ >= 0) {
            *cPtr++ = 1;
        } else {
            *cPtr++ = 0;
        }
    }
}
