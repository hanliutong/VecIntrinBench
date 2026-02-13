#include <riscv_vector.h>

#include <cstring>
#include <stdlib.h>
#include <stdint.h>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 

#define RGB_RED  0
#define RGB_GREEN  1
#define RGB_BLUE  2
#define RGB_PIXELSIZE 3

#define DCTSIZE             8

static void expand_right_edge(JSAMPARRAY image_data, int num_rows, JDIMENSION input_cols,
                  JDIMENSION output_cols)
{
  JSAMPROW ptr;
  JSAMPLE pixval;
  int count;
  int row;
  int numcols = (int)(output_cols - input_cols);

  if (numcols > 0) {
    for (row = 0; row < num_rows; row++) {
      ptr = image_data[row] + input_cols;
      pixval = ptr[-1];
      for (count = numcols; count > 0; count--)
        *ptr++ = pixval;
    }
  }
}


void h2v1_downsample(JDIMENSION image_width,
                               int max_v_samp_factor,
                               JDIMENSION v_samp_factor,
                               JDIMENSION width_in_blocks,
                               JSAMPARRAY input_data,
                               JSAMPARRAY output_data)
{
  JDIMENSION outrow, output_cols = width_in_blocks * DCTSIZE;
  JSAMPROW inptr, outptr;

  vuint8m2x2_t samples;
  vuint8m2_t even, odd, out;
  vuint16m4_t bias, out16;

  /* Generate alternating pattern of 0s and 1s by masking the first bit of the
   * element indices.
   */
  bias = __riscv_vid_v_u16m4(output_cols);
  bias = __riscv_vand_vx_u16m4(bias, 1, output_cols);

  expand_right_edge(input_data, max_v_samp_factor, image_width,
                    output_cols * 2);

  for (outrow = 0; outrow < v_samp_factor; outrow++) {
    JDIMENSION cols_remaining = output_cols;

    inptr = input_data[outrow];
    outptr = output_data[outrow];

    while (cols_remaining > 0) {
      /* vl = the number of 16-bit elements that can be stored in a 4-deep
       * RVV register group, up to a maximum of cols_remaining.  For example,
       * this will be 64 if the register width (VLEN) is 256 and there are at
       * least 64 samples left in the output row.
       */
      size_t vl = __riscv_vsetvl_e16m4(cols_remaining);

      /* Load 2 * vl adjacent samples into two 2-deep 8-bit-element register
       * groups, one group for the even-numbered columns and another for the
       * odd-numbered columns.  (We can safely load 2 * vl samples, because vl
       * is set based on the downsampled width.)
       */
      samples = __riscv_vlseg2e8_v_u8m2x2(inptr, vl);
      even = __riscv_vget_v_u8m2x2_u8m2(samples, 0);
      odd = __riscv_vget_v_u8m2x2_u8m2(samples, 1);

      /* Add adjacent sample values and bias. */
      out16 = __riscv_vwaddu_wv_u16m4(bias, even, vl);
      out16 = __riscv_vwaddu_wv_u16m4(out16, odd, vl);

      /* Divide total by 2, narrow to 8-bit, and store to memory. */
      out = __riscv_vnsrl_wx_u8m2(out16, 1, vl);
      __riscv_vse8_v_u8m2(outptr, out, vl);

      inptr += 2 * vl;
      outptr += vl;
      cols_remaining -= vl;
    }
  }
}
