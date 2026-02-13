#include <arm_neon.h>

void volk_32u_byteswap(uint32_t* intsToSwap, unsigned int num_points)
{
    uint32_t* inputPtr = (uint32_t*)intsToSwap;
    const unsigned int n8points = num_points / 8;
    uint8x16_t input;
    uint8x16_t idx = { 3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8, 15, 14, 13, 12 };

    unsigned int number = 0;
    for (number = 0; number < n8points; ++number) {
        input = vld1q_u8((uint8_t*)inputPtr);
        input = vqtbl1q_u8(input, idx);
        vst1q_u8((uint8_t*)inputPtr, input);
        inputPtr += 4;

        input = vld1q_u8((uint8_t*)inputPtr);
        input = vqtbl1q_u8(input, idx);
        vst1q_u8((uint8_t*)inputPtr, input);
        inputPtr += 4;
    }

    for (number = n8points * 8; number < num_points; ++number) {
        uint32_t output = *inputPtr;

        output = (((output >> 24) & 0xff) | ((output >> 8) & 0x0000ff00) |
                  ((output << 8) & 0x00ff0000) | ((output << 24) & 0xff000000));

        *inputPtr++ = output;
    }
}