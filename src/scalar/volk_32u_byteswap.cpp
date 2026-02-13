#include <inttypes.h>

void volk_32u_byteswap(uint32_t* intsToSwap, unsigned int num_points)
{
    uint32_t* inputPtr = intsToSwap;

    unsigned int point;
    for (point = 0; point < num_points; point++) {
        uint32_t output = *inputPtr;
        output = (((output >> 24) & 0xff) | ((output >> 8) & 0x0000ff00) |
                  ((output << 8) & 0x00ff0000) | ((output << 24) & 0xff000000));

        *inputPtr = output;
        inputPtr++;
    }
}
