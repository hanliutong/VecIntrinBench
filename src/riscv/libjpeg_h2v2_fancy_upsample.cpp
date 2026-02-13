#include <riscv_vector.h>

#include <stdint.h>
#define GETJSAMPLE(value)  ((int)(value))
typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 

void h2v2_fancy_upsample(int max_v_samp_factor,
                                   JDIMENSION downsampled_width,
                                   JSAMPARRAY input_data,
                                   JSAMPARRAY *output_data_ptr)
{
  JSAMPARRAY output_data = *output_data_ptr;
  JSAMPROW inptr_1, inptr0, inptr1, outptr0, outptr1;
  int inrow, outrow;

  /* Suffix '_1' = previous input row
   * Suffix '0' = current input row
   * Suffix '1' = next input row
   * Suffix 'a' = adjacent input samples
   * Suffix 'o' = odd-numbered output components
   * Suffix 'e' = even-numbered output components
   * Suffix 'u' = upper output row
   * Suffix 'l' = lower output row
   */
  vuint8m2_t samples_1, samples_1a, samples0, samples0a, samples1, samples1a;
  vuint8m2_t outuo, outue, outlo, outle;
  vuint16m4_t outuo16, outue16, outlo16, outle16;
  vuint8m2x2_t outu, outl;

  for (inrow = 0, outrow = 0; outrow < max_v_samp_factor; inrow++) {
    JDIMENSION cols_remaining = downsampled_width - 1;

    inptr_1 = input_data[inrow - 1];
    inptr0 = input_data[inrow];
    inptr1 = input_data[inrow + 1];
    outptr0 = output_data[outrow++];
    outptr1 = output_data[outrow++];

    /* Special case for the first column */
    *outptr0++ = (((*inptr0) * 3 + (*inptr_1)) * 4 + 8) >> 4;
    *outptr1++ = (((*inptr0) * 3 + (*inptr1)) * 4 + 8) >> 4;

    while (cols_remaining > 0) {
      /* vl = the number of 8-bit elements that can be stored in a 2-deep
       * RVV register group, up to a maximum of cols_remaining.  For example,
       * this will be 64 if the register width (VLEN) is 256 and there are at
       * least 64 samples left in the input row.
       */
      size_t vl = __riscv_vsetvl_e8m2(cols_remaining);

      /* Load samples (downsampled components) and adjacent samples from the
       * previous, current, and next rows into 2-deep 8-bit-element register
       * groups.
       */
      samples_1 = __riscv_vle8_v_u8m2(inptr_1, vl);
      samples_1a = __riscv_vslide1down_vx_u8m2(samples_1, inptr_1[vl], vl);
      samples0 = __riscv_vle8_v_u8m2(inptr0, vl);
      samples0a = __riscv_vslide1down_vx_u8m2(samples0, inptr0[vl], vl);
      samples1 = __riscv_vle8_v_u8m2(inptr1, vl);
      samples1a = __riscv_vslide1down_vx_u8m2(samples1, inptr1[vl], vl);

      /* Each sample is blended with neighboring samples to make a 2x2 grid of
       * upsampled components, as follows:
       *
       * Upper left ("even") upsampled component =
       * 9/16 * sample +
       * 3/16 * upper nearest neighbor sample +
       * 3/16 * left nearest neighbor sample +
       * 1/16 * upper left diagonal nearest neighbor sample
       *
       * Upper right ("odd") upsampled component =
       * 9/16 * sample +
       * 3/16 * upper nearest neighbor sample +
       * 3/16 * right nearest neighbor sample +
       * 1/16 * upper right diagonal nearest neighbor sample
       *
       * Lower left ("even") upsampled component =
       * 9/16 * sample +
       * 3/16 * left nearest neighbor sample +
       * 3/16 * lower nearest neighbor sample +
       * 1/16 * lower left diagonal nearest neighbor sample
       *
       * Lower right ("odd") upsampled component =
       * 9/16 * sample +
       * 3/16 * right nearest neighbor sample +
       * 3/16 * lower nearest neighbor sample +
       * 1/16 * lower right diagonal nearest neighbor sample
       *
       * Refer to the Neon implementation of this module for diagrams.
       *
       * We start with the odd-numbered upsampled components, because we've
       * already processed Column 0.  Thus, the even-numbered components
       * correspond to the next (adjacent) horizontal sample.
       *
       * Odd-numbered components are rounded toward 0, and even-numbered
       * components are rounded toward infinity.
       */

      /* outuo[i] = ((samples0[i] * 3 + samples_1[i]) * 3 +
       *             (samples0a[i] * 3 + samples_1a[i]) + 7) / 16
       */
      outuo16 = __riscv_vwaddu_vx_u16m4(samples_1a, 7, vl);  /* bias */
      outuo16 = __riscv_vwmaccu_vx_u16m4(outuo16, 3, samples0a, vl);
      outuo16 = __riscv_vwmaccu_vx_u16m4(outuo16, 3, samples_1, vl);
      outuo16 = __riscv_vwmaccu_vx_u16m4(outuo16, 9, samples0, vl);
      outuo = __riscv_vnclipu_wx_u8m2(outuo16, 4, __RISCV_VXRM_RDN, vl);

      /* outue[i] = ((samples0a[i] * 3 + samples_1a[i]) * 3 +
       *             (samples0[i] * 3 + samples_1[i]) + 8) / 16
       */
      outue16 = __riscv_vwaddu_vx_u16m4(samples_1, 8, vl);  /* bias */
      outue16 = __riscv_vwmaccu_vx_u16m4(outue16, 3, samples0, vl);
      outue16 = __riscv_vwmaccu_vx_u16m4(outue16, 3, samples_1a, vl);
      outue16 = __riscv_vwmaccu_vx_u16m4(outue16, 9, samples0a, vl);
      outue = __riscv_vnclipu_wx_u8m2(outue16, 4, __RISCV_VXRM_RDN, vl);

      /* outlo[i] = ((samples0[i] * 3 + samples1[i]) * 3 +
       *             (samples0a[i] * 3 + samples1a[i]) + 7) / 16
       */
      outlo16 = __riscv_vwaddu_vx_u16m4(samples1a, 7, vl);  /* bias */
      outlo16 = __riscv_vwmaccu_vx_u16m4(outlo16, 3, samples0a, vl);
      outlo16 = __riscv_vwmaccu_vx_u16m4(outlo16, 3, samples1, vl);
      outlo16 = __riscv_vwmaccu_vx_u16m4(outlo16, 9, samples0, vl);
      outlo = __riscv_vnclipu_wx_u8m2(outlo16, 4, __RISCV_VXRM_RDN, vl);

      /* outle[i] = ((samples0a[i] * 3 + samples1a[i]) * 3 +
       *             (samples0[i] * 3 + samples1[i]) + 8) / 16
       */
      outle16 = __riscv_vwaddu_vx_u16m4(samples1, 8, vl);  /* bias */
      outle16 = __riscv_vwmaccu_vx_u16m4(outle16, 3, samples0, vl);
      outle16 = __riscv_vwmaccu_vx_u16m4(outle16, 3, samples1a, vl);
      outle16 = __riscv_vwmaccu_vx_u16m4(outle16, 9, samples0a, vl);
      outle = __riscv_vnclipu_wx_u8m2(outle16, 4, __RISCV_VXRM_RDN, vl);

      /* Combine odd-numbered and even-numbered components into two 2-deep
       * 8-bit-element register groups.
       */
      outu = __riscv_vcreate_v_u8m2x2(outuo, outue);
      outl = __riscv_vcreate_v_u8m2x2(outlo, outle);

      /* Interleave the components into memory. */
      __riscv_vsseg2e8_v_u8m2x2(outptr0, outu, vl);
      __riscv_vsseg2e8_v_u8m2x2(outptr1, outl, vl);

      inptr_1 += vl;
      inptr0 += vl;
      inptr1 += vl;
      outptr0 += 2 * vl;
      outptr1 += 2 * vl;
      cols_remaining -= vl;
    }

    /* Special case for the last column */
    *outptr0++ = (((*inptr0) * 3 + (*inptr_1)) * 4 + 7) >> 4;
    *outptr1++ = (((*inptr0) * 3 + (*inptr1)) * 4 + 7) >> 4;
  }
}
