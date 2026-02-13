#include <riscv_vector.h>

#include <stdint.h>
#define GETJSAMPLE(value)  ((int)(value))
typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 

void h2v1_fancy_upsample(int max_v_samp_factor,
                                   JDIMENSION downsampled_width,
                                   JSAMPARRAY input_data,
                                   JSAMPARRAY *output_data_ptr)
{
  JSAMPARRAY output_data = *output_data_ptr;
  JSAMPROW inptr, outptr;
  int inrow;

  /* Suffix 'a' = adjacent input samples
   * Suffix 'o' = odd-numbered output components
   * Suffix 'e' = even-numbered output components
   */
  vuint8m4_t samples, samplesa, outo, oute;
  vuint16m8_t outo16, oute16;
  vuint8m4x2_t out;

  for (inrow = 0; inrow < max_v_samp_factor; inrow++) {
    JDIMENSION cols_remaining = downsampled_width - 1;

    inptr = input_data[inrow];
    outptr = output_data[inrow];

    /* Special case for the first column */
    *outptr++ = *inptr;

    while (cols_remaining > 0) {
      /* vl = the number of 8-bit elements that can be stored in a 4-deep
       * RVV register group, up to a maximum of cols_remaining.  For example,
       * this will be 128 if the register width (VLEN) is 256 and there are at
       * least 128 samples left in the input row.
       */
      size_t vl = __riscv_vsetvl_e8m4(cols_remaining);

      /* Load samples (downsampled components) and adjacent samples into 4-deep
       * 8-bit-element register groups.
       */
      samples = __riscv_vle8_v_u8m4(inptr, vl);
      samplesa = __riscv_vslide1down_vx_u8m4(samples, inptr[vl], vl);

      /* Each sample is blended with a neighboring sample to make a 2x1 grid of
       * upsampled components, as follows:
       *
       * Left ("even") upsampled component =
       * 3/4 * sample +
       * 1/4 * left nearest neighbor sample
       *
       * Right ("odd") upsampled component =
       * 3/4 * sample +
       * 1/4 * right nearest neighbor sample
       *
       * Refer to the Neon implementation of this module for diagrams.
       *
       * We start with the odd-numbered upsampled components, because we've
       * already processed Column 0.  Thus, the even-numbered components
       * correspond to the next (adjacent) horizontal sample.
       *
       * Odd-numbered components are rounded toward infinity, and even-numbered
       * components are rounded toward 0.
       */

      /* outo[i] = (samples[i] * 3 + samplesa[i] + 2) / 4 */
      outo16 = __riscv_vwaddu_vx_u16m8(samplesa, 2, vl);
      outo16 = __riscv_vwmaccu_vx_u16m8(outo16, 3, samples, vl);
      /* Right shift by 2 (divide by 4) and truncate to 8-bit (no rounding.) */
      outo = __riscv_vnclipu_wx_u8m4(outo16, 2, __RISCV_VXRM_RDN, vl);

      /* oute[i] = (samplesa[i] * 3 + samples[i] + 1) / 4 */
      oute16 = __riscv_vwaddu_vx_u16m8(samples, 1, vl);
      oute16 = __riscv_vwmaccu_vx_u16m8(oute16, 3, samplesa, vl);
      /* Right shift by 2 (divide to 4) and truncate to 8-bit (no rounding.) */
      oute = __riscv_vnclipu_wx_u8m4(oute16, 2, __RISCV_VXRM_RDN, vl);

      /* Combine odd-numbered and even-numbered components into two 4-deep
       * 8-bit-element register groups.
       */
      out = __riscv_vcreate_v_u8m4x2(outo, oute);

      /* Interleave the components into memory. */
      __riscv_vsseg2e8_v_u8m4x2(outptr, out, vl);

      inptr += vl;
      outptr += 2 * vl;
      cols_remaining -= vl;
    }

    /* Special case for the last column */
    *outptr = *inptr;
  }
}
