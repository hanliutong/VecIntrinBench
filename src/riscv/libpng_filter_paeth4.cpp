#include <riscv_vector.h>

void libpng_filter_paeth4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned char *rp_end = row + rowbytes;
    size_t bpp = 4;

    size_t vl = __riscv_vsetvl_e8m1(bpp);

    vuint8m1_t a = __riscv_vle8_v_u8m1(row, vl);

    vuint8m1_t c = __riscv_vle8_v_u8m1(prev_row, vl);

    a = __riscv_vadd_vv_u8m1(a, c, vl);

    __riscv_vse8_v_u8m1(row, a, vl);
    row += bpp;
    prev_row += bpp;

    while (row < rp_end)
    {
        vuint8m1_t b = __riscv_vle8_v_u8m1(prev_row, vl);
        prev_row += bpp;

        vuint8m1_t x = __riscv_vle8_v_u8m1(row, vl);

        vuint16m2_t p = __riscv_vwsubu_vv_u16m2(b, c, vl);
        vuint16m2_t pc = __riscv_vwsubu_vv_u16m2(a, c, vl);

        vuint16m2_t tmp = __riscv_vrsub_vx_u16m2(p, 0, vl);
        vuint16m2_t pa = __riscv_vminu_vv_u16m2(p, tmp, vl);

        tmp = __riscv_vrsub_vx_u16m2(pc, 0, vl);
        vuint16m2_t pb = __riscv_vminu_vv_u16m2(pc, tmp, vl);

        pc = __riscv_vadd_vv_u16m2(p, pc, vl);
        tmp = __riscv_vrsub_vx_u16m2(pc, 0, vl);
        pc = __riscv_vminu_vv_u16m2(pc, tmp, vl);

        vbool8_t m1 = __riscv_vmsltu_vv_u16m2_b8(pb, pa, vl);
        pa = __riscv_vmerge_vvm_u16m2(pa, pb, m1, vl);
        a = __riscv_vmerge_vvm_u8m1(a, b, m1, vl);

        vbool8_t m2 = __riscv_vmsltu_vv_u16m2_b8(pc, pa, vl);
        a = __riscv_vmerge_vvm_u8m1(a, c, m2, vl);

        a = __riscv_vadd_vv_u8m1(a, x, vl);

        __riscv_vse8_v_u8m1(row, a, vl);
        row += bpp;

        c = b;
    }
}
