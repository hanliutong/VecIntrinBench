#include <riscv_vector.h>

void libpng_filter_up(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    size_t len = rowbytes;

    for (size_t vl; len > 0; len -= vl, row += vl, prev_row += vl)
    {
        vl = __riscv_vsetvl_e8m8(len);

        vuint8m8_t prev_vals = __riscv_vle8_v_u8m8(prev_row, vl);
        vuint8m8_t row_vals = __riscv_vle8_v_u8m8(row, vl);

        row_vals = __riscv_vadd_vv_u8m8(row_vals, prev_vals, vl);

        __riscv_vse8_v_u8m8(row, row_vals, vl);
    }
}
