#include <arm_neon.h>

void libpng_filter_up(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned char *rp = row;
    unsigned char *rp_stop = row + rowbytes;
    const unsigned char *pp = prev_row;

    for (; rp < rp_stop; rp += 16, pp += 16)
    {
        uint8x16_t qrp, qpp;

        qrp = vld1q_u8(rp);
        qpp = vld1q_u8(pp);
        qrp = vaddq_u8(qrp, qpp);
        vst1q_u8(rp, qrp);
    }
}
