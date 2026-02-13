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
  int coeffs_remaining = DCTSIZE2;

  vint16m4_t in, shift, out;
  vuint16m4_t recip, corr, temp;
  vuint32m8_t product;
  vbool4_t mask;

  while (coeffs_remaining > 0) {
    /* vl = the number of 16-bit elements that can be stored in a 4-deep RVV
     * register group, up to a maximum of coeffs_remaining.  For example, this
     * will be 64 if the register width (VLEN) is 256, meaning that all 64
     * coefficients in the block can be processed in one pass.
     */
    size_t vl = __riscv_vsetvl_e16m4(coeffs_remaining);

    in = __riscv_vle16_v_i16m4(workspace, vl);
    recip = __riscv_vle16_v_u16m4((UDCTELEM *)divisors, vl);
    corr = __riscv_vle16_v_u16m4((UDCTELEM *)divisors + DCTSIZE2, vl);
    shift = __riscv_vle16_v_i16m4(divisors + 3 * DCTSIZE2, vl);

    /* mask[i] = in[i] < 0 ? 1 : 0 */
    mask = __riscv_vmslt_vx_i16m4_b4(in, 0, vl);
    /* Compute absolute value. */
    in = __riscv_vneg_v_i16m4_mu(mask, in, in, vl);
    temp = __riscv_vreinterpret_v_i16m4_u16m4(in);

    temp = __riscv_vadd_vv_u16m4(temp, corr, vl);
    product = __riscv_vwmulu_vv_u32m8(temp, recip, vl);
    shift = __riscv_vadd_vx_i16m4(shift, sizeof(DCTELEM) * 8, vl);
    temp = __riscv_vreinterpret_v_i16m4_u16m4(shift);
    temp = __riscv_vnsrl_wv_u16m4(product, temp, vl);

    out = __riscv_vreinterpret_v_u16m4_i16m4(temp);
    /* Restore sign to original product. */
    out = __riscv_vneg_v_i16m4_mu(mask, out, out, vl);
    __riscv_vse16_v_i16m4(coef_block, out, vl);

    workspace += vl;
    divisors += vl;
    coef_block += vl;
    coeffs_remaining -= vl;
  }
}
