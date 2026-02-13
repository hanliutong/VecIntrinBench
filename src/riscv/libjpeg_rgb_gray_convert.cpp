#include <riscv_vector.h>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 

#define F_0_114  7471
#define F_0_299  19595
#define F_0_587  38470
#define SCALEBITS  16

#define RGB_RED  0
#define RGB_GREEN  1
#define RGB_BLUE  2
#define RGB_PIXELSIZE 3

void rgb_gray_convert(JDIMENSION img_width, JSAMPARRAY input_buf,
                                JSAMPIMAGE output_buf,
                                JDIMENSION output_row, int num_rows)
{
  JSAMPROW inptr, outptr;

#if RGB_PIXELSIZE == 3
  vuint8m2x3_t rgb;
#else
  vuint8m2x4_t rgb;
#endif
  vuint8m2_t r, g, b, y;
  vuint16m4_t r16, g16, b16, y16;
  vuint32m8_t y32;

  while (--num_rows >= 0) {
    JDIMENSION cols_remaining = img_width;

    inptr = *input_buf++;
    outptr = output_buf[0][output_row];
    output_row++;

    while (cols_remaining > 0) {
      /* vl = the number of 16-bit elements that can be stored in a 4-deep
       * RVV register group, up to a maximum of cols_remaining.  For example,
       * this will be 64 if the register width (VLEN) is 256 and there are at
       * least 64 pixels left in the row.
       */
      size_t vl = __riscv_vsetvl_e16m4(cols_remaining);

      /* Unpack vl pixels from memory into three 2-deep 8-bit-element register
       * groups (one group per component.)
       */
      rgb = __riscv_vlseg3e8_v_u8m2x3(inptr, vl);
      /* Extract each component into its own 2-deep 8-bit-element register
       * group, depending on the component index.
       */
      r = __riscv_vget_v_u8m2x3_u8m2(rgb, RGB_RED);
      g = __riscv_vget_v_u8m2x3_u8m2(rgb, RGB_GREEN);
      b = __riscv_vget_v_u8m2x3_u8m2(rgb, RGB_BLUE);

      /* Widen each component register group to a 4-deep 16-bit-element
       * register group.
       */
      r16 = __riscv_vzext_vf2_u16m4(r, vl);
      g16 = __riscv_vzext_vf2_u16m4(g, vl);
      b16 = __riscv_vzext_vf2_u16m4(b, vl);

      /* Y  =  0.29900 * R + 0.58700 * G + 0.11400 * B */

      y32 = __riscv_vwmulu_vx_u32m8(r16, F_0_299, vl);
      y32 = __riscv_vwmaccu_vx_u32m8(y32, F_0_587, g16, vl);
      y32 = __riscv_vwmaccu_vx_u32m8(y32, F_0_114, b16, vl);
      /* Narrow to 16-bit and round. */
      y16 = __riscv_vnclipu_wx_u16m4(y32, SCALEBITS, __RISCV_VXRM_RNU, vl);
      /* Narrow to 8-bit and store to memory. */
      y = __riscv_vncvt_x_x_w_u8m2(y16, vl);
      __riscv_vse8_v_u8m2(outptr, y, vl);

      inptr += vl * RGB_PIXELSIZE;
      outptr += vl;
      cols_remaining -= vl;
    }
  }
}
