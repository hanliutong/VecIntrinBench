#include <riscv_vector.h>

#include <stdint.h>
#define GETJSAMPLE(value)  ((int)(value))
typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 



void h2v1_upsample(int max_v_samp_factor,
                             JDIMENSION output_width,
                             JSAMPARRAY input_data,
                             JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    JSAMPROW inptr, outptr;
    int inrow, outcol;
    size_t vl;

    vuint8m8_t samples;

    for (inrow = 0; inrow < max_v_samp_factor; inrow++)
    {
        inptr = input_data[inrow];
        outptr = output_data[inrow];

        /* p0(upsampled) = p1(upsampled) = s0
         * p2(upsampled) = p3(upsampled) = s1 
         */
        for (outcol = output_width; outcol > 0;
             outcol -= 2 * vl, inptr += vl, outptr += 2 * vl)
        {
            vl = __riscv_vsetvl_e8m8((outcol + 1) / 2);

            samples = __riscv_vle8_v_u8m8(inptr, vl);

            __riscv_vsse8_v_u8m8(outptr, 2 * sizeof(JSAMPLE), samples, vl);
            __riscv_vsse8_v_u8m8(outptr + 1, 2 * sizeof(JSAMPLE), samples, vl);
        }

    }
}
