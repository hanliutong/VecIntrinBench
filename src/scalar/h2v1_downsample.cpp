/*
 * Standalone downsampling functions
 * Extracted from libjpeg-turbo jcsample.c
 */

#include <stdint.h>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

/*
 * Expand a component horizontally from width input_cols to width output_cols,
 * by duplicating the rightmost samples.
 * This is used to pad the input data to ensure all output samples can be generated.
 */
static void expand_right_edge(JSAMPARRAY image_data, int num_rows, 
                             JDIMENSION input_cols, JDIMENSION output_cols)
{
    JSAMPROW ptr;
    JSAMPLE pixval;
    int count;
    int row;
    int numcols = (int)(output_cols - input_cols);

    if (numcols > 0) {
        for (row = 0; row < num_rows; row++) {
            ptr = image_data[row] + input_cols;
            pixval = ptr[-1];            for (count = numcols; count > 0; count--)
                *ptr++ = pixval;        }
    }
}

/*
 * Downsample pixel values with 2:1 horizontal and 1:1 vertical ratio.
 * This version handles the common case of 2:1 horizontal and 1:1 vertical,
 * without smoothing.
 *
 * A note about the "bias" calculations: when rounding fractional values to
 * integer, we do not want to always round 0.5 up to the next integer.
 * If we did that, we'd introduce a noticeable bias towards larger values.
 * Instead, this code is arranged so that 0.5 will be rounded up or down at
 * alternate pixel locations (a simple ordered dither pattern).
 *
 * Parameters:
 *   image_width       - Width of the input image in pixels  
 *   max_v_samp_factor - Maximum vertical sampling factor (typically 2)
 *   v_samp_factor     - Vertical sampling factor for this component 
 *   width_in_blocks   - Width of output in DCT blocks (output_width = width_in_blocks * 8)
 *   input_data        - Array of pointers to input scanlines
 *   output_data       - Array of pointers to output scanlines
 */
void h2v1_downsample(JDIMENSION image_width, int max_v_samp_factor,
                     JDIMENSION v_samp_factor, JDIMENSION width_in_blocks,
                     JSAMPARRAY input_data, JSAMPARRAY output_data)
{
    int outrow;
    JDIMENSION outcol;
    JDIMENSION output_cols = width_in_blocks * 8;    JSAMPROW inptr, outptr;
    int bias;

    /* Expand input data enough to let all the output samples be generated
     * by the standard loop. Special-casing padded output would be more
     * efficient.
     */
    expand_right_edge(input_data, max_v_samp_factor, image_width,
                      output_cols * 2);

    for (outrow = 0; outrow < (int)v_samp_factor; outrow++) {
        outptr = output_data[outrow];
        inptr = input_data[outrow];
        bias = 0;
        for (outcol = 0; outcol < output_cols; outcol++) {
            *outptr++ = (JSAMPLE)((inptr[0] + inptr[1] + bias) >> 1);
            bias ^= 1;            inptr += 2;
        }
    }
}
