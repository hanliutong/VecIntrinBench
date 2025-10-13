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
    int inrow, outrow, outcol;
    size_t vl;

    vuint8m8_t samples;

    for (inrow = 0, outrow = 0; outrow < max_v_samp_factor; inrow++)
    {
        inptr = input_data[inrow];
        outptr0 = output_data[outrow++];
        outptr1 = output_data[outrow++];

        /* p0(upsampled) = p1(upsampled) = p4(upsampled) = p5(upsampled) = s0A
         * p2(upsampled) = p3(upsampled) = p6(upsampled) = p7(upsampled) = s1A
         * p8(upsampled) = p9(upsampled) = p12(upsampled) = p13(upsampled) = s0B
         * p10(upsampled) = p11(upsampled) = p14(upsampled) = p15(upsampled) = s1B
         */
        for (outcol = output_width; outcol > 0;
             outcol -= 2 * vl, inptr += vl, outptr0 += 2 * vl, outptr1 += 2 * vl)
        {
            vl = __riscv_vsetvl_e8m8((outcol + 1) / 2);

            samples = __riscv_vle8_v_u8m8(inptr, vl);

            __riscv_vsse8_v_u8m8(outptr0, 2 * sizeof(JSAMPLE), samples, vl);
            __riscv_vsse8_v_u8m8(outptr0 + 1, 2 * sizeof(JSAMPLE), samples, vl);
            __riscv_vsse8_v_u8m8(outptr1, 2 * sizeof(JSAMPLE), samples, vl);
            __riscv_vsse8_v_u8m8(outptr1 + 1, 2 * sizeof(JSAMPLE), samples, vl);
        }
    }
}
