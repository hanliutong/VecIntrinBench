#include <riscv_vector.h>

void libpng_filter_avg4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned char *rp_end = row + rowbytes;
    size_t bpp = 4;

    size_t vl = __riscv_vsetvl_e8m1(bpp);

    vuint8m1_t b = __riscv_vle8_v_u8m1(prev_row, vl);
    prev_row += bpp;

    vuint8m1_t x = __riscv_vle8_v_u8m1(row, vl);

    b = __riscv_vsrl_vx_u8m1(b, 1, vl);

    vuint8m1_t a = __riscv_vadd_vv_u8m1(b, x, vl);

    __riscv_vse8_v_u8m1(row, a, vl);
    row += bpp;

    while (row < rp_end)
    {
        b = __riscv_vle8_v_u8m1(prev_row, vl);
        prev_row += bpp;

        x = __riscv_vle8_v_u8m1(row, vl);

        a = __riscv_vaaddu_vv_u8m1(a, b, 2, vl);

        a = __riscv_vadd_vv_u8m1(a, x, vl);

        __riscv_vse8_v_u8m1(row, a, vl);
        row += bpp;
    }
}
