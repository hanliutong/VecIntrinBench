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
    int inrow, incol;
    size_t vl;

    vuint8m4_t this_, shift, v0, v1;

    vuint16m8_t w0, w1;

    for (inrow = 0; inrow < max_v_samp_factor; inrow++)
    {
        inptr = input_data[inrow];
        outptr = output_data[inrow];

        *outptr++ = (JSAMPLE)GETJSAMPLE(*inptr);

        size_t VL = __riscv_vsetvlmax_e8m4();
        for (incol = downsampled_width - 1; incol > 0;
             incol -= vl, inptr += vl, outptr += 2 * vl)
        {
            vl = __riscv_vsetvl_e8m4(incol < VL ? incol : VL);

            this_ = __riscv_vle8_v_u8m4(inptr, vl);
            shift = __riscv_vle8_v_u8m4(inptr + 1, vl);

            w0 = __riscv_vwmaccu_vx_u16m8(__riscv_vwaddu_vx_u16m8(shift, 2, vl), 3, this_, vl);

            w1 = __riscv_vwmaccu_vx_u16m8(__riscv_vwaddu_vx_u16m8(this_, 1, vl), 3, shift, vl);

            v0 = __riscv_vnclipu_wx_u8m4(w0, 2, __RISCV_VXRM_RDN, vl);            v1 = __riscv_vnclipu_wx_u8m4(w1, 2, __RISCV_VXRM_RDN, vl);

            __riscv_vsseg2e8_v_u8m4x2(outptr, __riscv_vcreate_v_u8m4x2(v0, v1), vl);
        }


        *outptr = (JSAMPLE)GETJSAMPLE(*inptr);
    }
}
