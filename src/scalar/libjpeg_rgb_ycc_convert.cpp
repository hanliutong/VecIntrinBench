#include <stdint.h>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;
typedef unsigned int JDIMENSION;
typedef long JLONG;

#define RGB_RED     0
#define RGB_GREEN   1
#define RGB_BLUE    2
#define RGB_PIXELSIZE 3

#define SCALEBITS       16
#define MAXJSAMPLE      255
#define CENTERJSAMPLE   128
#define CBCR_OFFSET     ((JLONG)CENTERJSAMPLE << SCALEBITS)
#define ONE_HALF        ((JLONG)1 << (SCALEBITS - 1))
#define FIX(x)          ((JLONG)((x) * (1L << SCALEBITS) + 0.5))

#define R_Y_OFF         0
#define G_Y_OFF         (1 * (MAXJSAMPLE + 1))
#define B_Y_OFF         (2 * (MAXJSAMPLE + 1))
#define R_CB_OFF        (3 * (MAXJSAMPLE + 1))
#define G_CB_OFF        (4 * (MAXJSAMPLE + 1))
#define B_CB_OFF        (5 * (MAXJSAMPLE + 1))
#define R_CR_OFF        B_CB_OFF
#define G_CR_OFF        (6 * (MAXJSAMPLE + 1))
#define B_CR_OFF        (7 * (MAXJSAMPLE + 1))
#define TABLE_SIZE      (8 * (MAXJSAMPLE + 1))

#define RANGE_LIMIT(value)  ((value) < 0 ? 0 : ((value) > MAXJSAMPLE ? MAXJSAMPLE : (value)))

static JLONG rgb_ycc_tab[TABLE_SIZE];
static int table_initialized = 0;

/*
 * Initialize the RGB to YCbCr conversion table
 * This implements the CCIR 601-1 conversion equations:
 *      Y  =  0.29900 * R + 0.58700 * G + 0.11400 * B
 *      Cb = -0.16874 * R - 0.33126 * G + 0.50000 * B  + CENTERJSAMPLE
 *      Cr =  0.50000 * R - 0.41869 * G - 0.08131 * B  + CENTERJSAMPLE
 */
static void init_rgb_ycc_table(void)
{
    JLONG i;
    
    if (table_initialized)
        return;
    
    for (i = 0; i <= MAXJSAMPLE; i++) {
        rgb_ycc_tab[i + R_Y_OFF] = FIX(0.29900) * i;
        rgb_ycc_tab[i + G_Y_OFF] = FIX(0.58700) * i;
        rgb_ycc_tab[i + B_Y_OFF] = FIX(0.11400) * i + ONE_HALF;
        rgb_ycc_tab[i + R_CB_OFF] = (-FIX(0.16874)) * i;
        rgb_ycc_tab[i + G_CB_OFF] = (-FIX(0.33126)) * i;
        /* We use a rounding fudge-factor of 0.5-epsilon for Cb and Cr.
         * This ensures that the maximum output will round to MAXJSAMPLE
         * not MAXJSAMPLE+1, and thus that we don't have to range-limit.
         */
        rgb_ycc_tab[i + B_CB_OFF] = FIX(0.50000) * i + CBCR_OFFSET + ONE_HALF - 1;
        /* B=>Cb and R=>Cr tables are the same
         * rgb_ycc_tab[i + R_CR_OFF] = FIX(0.50000) * i + CBCR_OFFSET + ONE_HALF - 1;
         */
        rgb_ycc_tab[i + G_CR_OFF] = (-FIX(0.41869)) * i;
        rgb_ycc_tab[i + B_CR_OFF] = (-FIX(0.08131)) * i;
    }
    
    table_initialized = 1;
}

/*
 * Convert RGB samples to YCbCr colorspace.
 * 
 * This function converts interleaved RGB pixel data to separate Y, Cb, Cr planes.
 * The input buffer contains RGB pixels in interleaved format (RGBRGBRGB...).
 * The output buffers contain separate planes for Y, Cb, and Cr components.
 *
 * Parameters:
 *   image_width  - Width of the image in pixels
 *   input_buf    - Array of pointers to input scanlines (RGB format)
 *   output_buf   - Array of pointers to output planes [Y, Cb, Cr]
 *   output_row   - Starting row in output buffers
 *   num_rows     - Number of rows to convert
 */
void rgb_ycc_convert(JDIMENSION image_width, JSAMPARRAY input_buf,
                     JSAMPIMAGE output_buf, JDIMENSION output_row, int num_rows)
{
    int r, g, b;
    JLONG *ctab;
    JSAMPROW inptr;
    JSAMPROW outptr0, outptr1, outptr2;
    JDIMENSION col;
    JDIMENSION num_cols = image_width;
    
    init_rgb_ycc_table();
    ctab = rgb_ycc_tab;
    
    while (--num_rows >= 0) {
        inptr = *input_buf++;
        outptr0 = output_buf[0][output_row];        outptr1 = output_buf[1][output_row];        outptr2 = output_buf[2][output_row];        output_row++;
        
        for (col = 0; col < num_cols; col++) {
            r = RANGE_LIMIT(inptr[RGB_RED]);
            g = RANGE_LIMIT(inptr[RGB_GREEN]);
            b = RANGE_LIMIT(inptr[RGB_BLUE]);
            inptr += RGB_PIXELSIZE;
            
            /* If the inputs are 0..MAXJSAMPLE, the outputs of these equations
             * must be too; we do not need an explicit range-limiting operation.
             * Hence the value being shifted is never negative, and we don't
             * need the general RIGHT_SHIFT macro.
             */
            

            outptr0[col] = (JSAMPLE)((ctab[r + R_Y_OFF] + ctab[g + G_Y_OFF] +
                                     ctab[b + B_Y_OFF]) >> SCALEBITS);
            

            outptr1[col] = (JSAMPLE)((ctab[r + R_CB_OFF] + ctab[g + G_CB_OFF] +
                                     ctab[b + B_CB_OFF]) >> SCALEBITS);
            

            outptr2[col] = (JSAMPLE)((ctab[r + R_CR_OFF] + ctab[g + G_CR_OFF] +
                                     ctab[b + B_CR_OFF]) >> SCALEBITS);
        }
    }
}
