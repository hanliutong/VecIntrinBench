#include <riscv_vector.h>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;

typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef short DCTELEM;
typedef unsigned short UDCTELEM;

#define CENTERJSAMPLE  128
#define DCTSIZE             8
#define DCTSIZE2 64

void quantize(short* coef_block, DCTELEM *divisors,
                        DCTELEM *workspace)
{
    short* out_ptr = coef_block;
    DCTELEM *in_ptr = workspace;
    UDCTELEM *recip_ptr = (UDCTELEM *)divisors;
    UDCTELEM *corr_ptr = (UDCTELEM *)divisors + DCTSIZE2;
    DCTELEM *shift_ptr = divisors + 3 * DCTSIZE2;
    int cols;

    vint16m4_t out, shift;
    vuint16m4_t temp, recip, corr, ushift;
    vuint32m8_t product;
    vbool4_t mask;
    size_t vl;

    for (cols = DCTSIZE2; cols > 0; cols -= vl,
         in_ptr += vl, out_ptr += vl, recip_ptr += vl, corr_ptr += vl, shift_ptr += vl)
    {
        vl = __riscv_vsetvl_e16m4(cols);

        out = __riscv_vle16_v_i16m4(in_ptr, vl);
        recip = __riscv_vle16_v_u16m4(recip_ptr, vl);
        corr = __riscv_vle16_v_u16m4(corr_ptr, vl);
        shift = __riscv_vle16_v_i16m4(shift_ptr, vl);


        mask = __riscv_vmslt_vx_i16m4_b4(out, 0, vl);
        out = __riscv_vneg_v_i16m4_mu(mask, out, out, vl);
        temp = __riscv_vreinterpret_v_i16m4_u16m4(out);

        temp = __riscv_vadd_vv_u16m4(temp, corr, vl);
        product = __riscv_vwmulu_vv_u32m8(temp, recip, vl);
        shift = __riscv_vadd_vx_i16m4(shift, sizeof(DCTELEM) * 8, vl);
        ushift = __riscv_vreinterpret_v_i16m4_u16m4(shift);
        temp = __riscv_vnsrl_wv_u16m4(product, ushift, vl);

        out = __riscv_vreinterpret_v_u16m4_i16m4(temp);
        out = __riscv_vneg_v_i16m4_mu(mask, out, out, vl);
        __riscv_vse16_v_i16m4(out_ptr, out, vl);
    }
}