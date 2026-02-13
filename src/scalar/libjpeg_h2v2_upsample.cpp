/*
 * Standalone upsampling functions extracted from libjpeg-turbo
 * Original functions from src/jdsample.c
 *
 * These are the scalar (non-SIMD) versions of upsampling algorithms
 * used in JPEG decompression.
 */

#include <stdint.h>
#include <string.h>


typedef uint8_t JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef uint32_t JDIMENSION;


static void
jcopy_sample_rows(JSAMPARRAY input_array, int source_row,
                  JSAMPARRAY output_array, int dest_row,
                  int num_rows, JDIMENSION num_cols)
{
  JSAMPROW inptr, outptr;
  JDIMENSION count;
  int row;

  for (row = 0; row < num_rows; row++) {
    inptr = input_array[source_row + row];
    outptr = output_array[dest_row + row];
    for (count = 0; count < num_cols; count++) {
      *outptr++ = *inptr++;
    }
  }
}

/*
 * Fast processing for the common case of 2:1 horizontal and 2:1 vertical.
 * It's still a box filter.
 */
void h2v2_upsample(int max_v_samp_factor, JDIMENSION output_width,
                   JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
  JSAMPARRAY output_data = *output_data_ptr;
  JSAMPROW inptr, outptr;
  JSAMPLE invalue;
  JSAMPROW outend;
  int inrow, outrow;

  inrow = 0;
  outrow = 0;
  while (outrow < max_v_samp_factor) {
    inptr = input_data[inrow];
    outptr = output_data[outrow];
    outend = outptr + output_width;
    while (outptr < outend) {
      invalue = *inptr++;
      *outptr++ = invalue;
      *outptr++ = invalue;
    }
    jcopy_sample_rows(output_data, outrow, output_data, outrow + 1, 1,
                      output_width);
    inrow++;
    outrow += 2;
  }
}
