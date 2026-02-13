#include <riscv_vector.h>

void libpng_filter_sub4(unsigned char *row, int rowbytes)
{
    unsigned char *rp_end = row + rowbytes;
    size_t bpp = 4;

    size_t vl = __riscv_vsetvl_e8m1(bpp);

    vuint8m1_t a = __riscv_vle8_v_u8m1(row, vl);
    row += bpp;

    while (row < rp_end)
    {
        vuint8m1_t x = __riscv_vle8_v_u8m1(row, vl);

        a = __riscv_vadd_vv_u8m1(a, x, vl);

        __riscv_vse8_v_u8m1(row, a, vl);
        row += bpp;
    }
}
