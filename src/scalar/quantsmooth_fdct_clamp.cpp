#include <stdint.h>

#define DCTSIZE 8
#define DCTSIZE2 64

void quantsmooth_fdct_clamp(short* coef, const unsigned short* quantval, const float* buf, int n) {
    for (int x = 0; x < n * n; x++) {
        int div = quantval[x];
        int coef1 = coef[x];
        int a0 = (int16_t)quantval[x + DCTSIZE2];
        int qshr = (int16_t)quantval[x + DCTSIZE2 * 2];
        a0 = (a0 * coef1 >> 16) + coef1;
        a0 = (-a0 * qshr + 0x4000) >> 15;
        a0 *= div;
        
        int d0 = (div - 1) >> 1;
        int d1 = div >> 1;
        int dh = a0 + (a0 < 0 ? d1 : d0);
        int dl = a0 - (a0 > 0 ? d1 : d0);
        
        int add = (int)(buf[x] + (buf[x] < 0 ? -0.5f : 0.5f));
        if (add > dh) add = dh;
        if (add < dl) add = dl;
        coef[x] = add;
    }
}
