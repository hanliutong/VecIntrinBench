#include <riscv_vector.h>

#include <stdint.h>
#include <cstring>
typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 
#define RGB_RED  0
#define RGB_GREEN  1
#define RGB_BLUE  2
#define RGB_PIXELSIZE 3

#define F_0_081  5329
#define F_0_114  7471
#define F_0_168  11059
#define F_0_250  16384
#define F_0_299  19595
#define F_0_331  21709
#define F_0_418  27439
#define F_0_500  32768
#define F_0_587  38470

#define SCALEBITS  16
#define CENTERJSAMPLE   128
#define ONE_HALF  (1 << (SCALEBITS - 1))
#define SCALED_CENTERJSAMPLE (CENTERJSAMPLE << SCALEBITS)

void rgb_ycc_convert(JDIMENSION img_width, JSAMPARRAY input_buf,
                               JSAMPIMAGE output_buf,
                               JDIMENSION output_row, int num_rows)
{
  JSAMPROW inptr, outptr0, outptr1, outptr2;

#if RGB_PIXELSIZE == 3
  vuint8m1x3_t rgb;
#else
  vuint8m1x4_t rgb;
#endif
  vuint8m1_t r, g, b, y, cb, cr;
  vuint16m2_t r16, g16, b16, y16, cb16, cr16;
  vuint32m4_t y32, cb32, cr32, tmp;

  while (--num_rows >= 0) {
    JDIMENSION cols_remaining = img_width;

    inptr = *input_buf++;
    outptr0 = output_buf[0][output_row];
    outptr1 = output_buf[1][output_row];
    outptr2 = output_buf[2][output_row];
    output_row++;

    while (cols_remaining > 0) {
      /* vl = the number of 16-bit elements that can be stored in a 2-deep
       * RVV register group, up to a maximum of cols_remaining.  For example,
       * this will be 32 if the register width (VLEN) is 256 and there are at
       * least 32 pixels left in the row.
       */
      size_t vl = __riscv_vsetvl_e16m2(cols_remaining);

      /* Unpack vl pixels from memory into three 1-deep 8-bit-element register
       * groups (one group per component.)
       */
      rgb = __riscv_vlseg3e8_v_u8m1x3(inptr, vl);
      /* Extract each component into its own 1-deep 8-bit-element register
       * group, depending on the component index.
       */
      r = __riscv_vget_v_u8m1x3_u8m1(rgb, RGB_RED);
      g = __riscv_vget_v_u8m1x3_u8m1(rgb, RGB_GREEN);
      b = __riscv_vget_v_u8m1x3_u8m1(rgb, RGB_BLUE);


      /* Widen each component register group to a 2-deep 16-bit-element
       * register group.
       */
      r16 = __riscv_vzext_vf2_u16m2(r, vl);
      g16 = __riscv_vzext_vf2_u16m2(g, vl);
      b16 = __riscv_vzext_vf2_u16m2(b, vl);

      /* Y  =  0.29900 * R + 0.58700 * G + 0.11400 * B
       * Cb = -0.16874 * R - 0.33126 * G + 0.50000 * B + CENTERJSAMPLE
       * Cr =  0.50000 * R - 0.41869 * G - 0.08131 * B + CENTERJSAMPLE
       */

      y32 = __riscv_vwmulu_vx_u32m4(r16, F_0_299, vl);
      y32 = __riscv_vwmaccu_vx_u32m4(y32, F_0_587, g16, vl);
      y32 = __riscv_vwmaccu_vx_u32m4(y32, F_0_114, b16, vl);
      /* Narrow to 16-bit and round. */
      y16 = __riscv_vnclipu_wx_u16m2(y32, SCALEBITS, __RISCV_VXRM_RNU, vl);
      /* Narrow to 8-bit and store to memory. */
      y = __riscv_vncvt_x_x_w_u8m1(y16, vl);
      __riscv_vse8_v_u8m1(outptr0, y, vl);

      cb32 = __riscv_vwmulu_vx_u32m4(b16, F_0_500, vl);
      cb32 = __riscv_vadd_vx_u32m4(cb32, SCALED_CENTERJSAMPLE + ONE_HALF - 1,
                                   vl);
      tmp = __riscv_vwmulu_vx_u32m4(g16, F_0_331, vl);
      cb32 = __riscv_vsub_vv_u32m4(cb32, tmp, vl);
      tmp = __riscv_vwmulu_vx_u32m4(r16, F_0_168, vl);
      cb32 = __riscv_vsub_vv_u32m4(cb32, tmp, vl);
      /* Narrow to 16-bit and round. */
      cb16 = __riscv_vnsrl_wx_u16m2(cb32, SCALEBITS, vl);
      /* Narrow to 8-bit and store to memory. */
      cb = __riscv_vncvt_x_x_w_u8m1(cb16, vl);
      __riscv_vse8_v_u8m1(outptr1, cb, vl);

      cr32 = __riscv_vwmulu_vx_u32m4(r16, F_0_500, vl);
      cr32 = __riscv_vadd_vx_u32m4(cr32, SCALED_CENTERJSAMPLE + ONE_HALF - 1,
                                   vl);
      tmp = __riscv_vwmulu_vx_u32m4(g16, F_0_418, vl);
      cr32 = __riscv_vsub_vv_u32m4(cr32, tmp, vl);
      tmp = __riscv_vwmulu_vx_u32m4(b16, F_0_081, vl);
      cr32 = __riscv_vsub_vv_u32m4(cr32, tmp, vl);
      /* Narrow to 16-bit and round. */
      cr16 = __riscv_vnsrl_wx_u16m2(cr32, SCALEBITS, vl);
      /* Narrow to 8-bit and store to memory. */
      cr = __riscv_vncvt_x_x_w_u8m1(cr16, vl);
      __riscv_vse8_v_u8m1(outptr2, cr, vl);

      inptr += vl * RGB_PIXELSIZE;
      outptr0 += vl;
      outptr1 += vl;
      outptr2 += vl;
      cols_remaining -= vl;
    }
  }
}
