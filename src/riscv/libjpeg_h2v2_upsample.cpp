#include <riscv_vector.h>

#include <stdint.h>
#define GETJSAMPLE(value)  ((int)(value))
typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 

void h2v2_upsample(int max_v_samp_factor,
                             JDIMENSION output_width,
                             JSAMPARRAY input_data,
                             JSAMPARRAY *output_data_ptr)
{
  JSAMPARRAY output_data = *output_data_ptr;
  JSAMPROW inptr, outptr0, outptr1;
  int inrow, outrow;

  vuint8m4_t samples;
  vuint8m4x2_t out;

  for (inrow = 0, outrow = 0; outrow < max_v_samp_factor; inrow++) {
    int cols_remaining = (int)output_width;

    inptr = input_data[inrow];
    outptr0 = output_data[outrow++];
    outptr1 = output_data[outrow++];

    while (cols_remaining > 0) {
      /* vl = the number of 8-bit elements that can be stored in a 4-deep
       * RVV register group, up to a maximum of ceil(cols_remaining / 2).  For
       * example, this will be 128 if the register width (VLEN) is 256 and
       * there are at least 256 samples left in the output row.
       */
      size_t vl = __riscv_vsetvl_e8m4((cols_remaining + 1) / 2);

      /* Load samples (downsampled components) into a 4-deep 8-bit-element
       * register group.
       */
      samples = __riscv_vle8_v_u8m4(inptr, vl);

      /* Combine samples into two identical 4-deep 8-bit-element register
       * groups.
       */
      out = __riscv_vcreate_v_u8m4x2(samples, samples);

      /* Interleave the samples into memory, effectively duplicating each.
       * (This stores 2 * vl samples from each row, which we can safely do
       * because vl is set based on the downsampled width.)
       */
      __riscv_vsseg2e8_v_u8m4x2(outptr0, out, vl);
      __riscv_vsseg2e8_v_u8m4x2(outptr1, out, vl);

      inptr += vl;
      outptr0 += 2 * vl;
      outptr1 += 2 * vl;
      cols_remaining -= 2 * vl;
    }
  }
}
