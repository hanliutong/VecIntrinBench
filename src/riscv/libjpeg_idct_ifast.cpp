
#include <riscv_vector.h>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;

typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE; 
typedef short JCOEF;
typedef JCOEF *JCOEFPTR;
typedef short IFAST_MULT_TYPE;

#define DCTSIZE             8
#define DCTSIZE2            64
#define CENTERJSAMPLE    128
typedef short DCTELEM;
#define MAXJSAMPLE       255

#define FIX_1_082  277
#define FIX_1_414  362
#define FIX_1_847  473
#define FIX_2_613  669

#define CONST_BITS  8
#define PASS1_BITS  2

#define TRANSPOSE_8x8(row, col) { \
  vint8m1_t veven = __riscv_vmv_v_x_i8m1(-86, __riscv_vsetvlmax_e8m1()); \
  vint8m1_t vodd = __riscv_vnot(veven, __riscv_vsetvlmax_e8m1()); \
  size_t VL; \
  vint64m1_t r04l, r04h, r15l, r15h, r26l, r26h, r37l, r37h; \
  vint32m1_t c01e, c01o, c23e, c23o, c45e, c45o, c67e, c67o; \
  \
  /* row##0 = 00 01 02 03 04 05 06 07 \
   * row##1 = 10 11 12 13 14 15 16 17 \
   * row##2 = 20 21 22 23 24 25 26 27 \
   * row##3 = 30 31 32 33 34 35 36 37 \
   * row##4 = 40 41 42 43 44 45 46 47 \
   * row##5 = 50 51 52 53 54 55 56 57 \
   * row##6 = 60 61 62 63 64 65 66 67 \
   * row##7 = 70 71 72 73 74 75 76 77 \
   */ \
  \
  VL = __riscv_vsetvlmax_e64m1(); \
  r04l = __riscv_vslide1up_mu(__riscv_vreinterpret_b64(veven), \
                              __riscv_vreinterpret_i64m1(row##0), \
                              __riscv_vreinterpret_i64m1(row##4), 0, VL); \
                                              /* 00 01 02 03 | 40 41 42 43 */ \
  r15l = __riscv_vslide1up_mu(__riscv_vreinterpret_b64(veven), \
                              __riscv_vreinterpret_i64m1(row##1), \
                              __riscv_vreinterpret_i64m1(row##5), 0, VL); \
                                              /* 10 11 12 13 | 50 51 52 53 */ \
  r26l = __riscv_vslide1up_mu(__riscv_vreinterpret_b64(veven), \
                              __riscv_vreinterpret_i64m1(row##2), \
                              __riscv_vreinterpret_i64m1(row##6), 0, VL); \
                                              /* 20 21 22 23 | 60 61 62 63 */ \
  r37l = __riscv_vslide1up_mu(__riscv_vreinterpret_b64(veven), \
                              __riscv_vreinterpret_i64m1(row##3), \
                              __riscv_vreinterpret_i64m1(row##7), 0, VL); \
                                              /* 30 31 32 33 | 70 71 72 73 */ \
  r04h = __riscv_vslide1down_mu(__riscv_vreinterpret_b64(vodd), \
                                __riscv_vreinterpret_i64m1(row##4), \
                                __riscv_vreinterpret_i64m1(row##0), 0, VL); \
                                              /* 04 05 06 07 | 44 45 46 47 */ \
  r15h = __riscv_vslide1down_mu(__riscv_vreinterpret_b64(vodd), \
                                __riscv_vreinterpret_i64m1(row##5), \
                                __riscv_vreinterpret_i64m1(row##1), 0, VL); \
                                              /* 14 15 16 17 | 54 55 56 57 */ \
  r26h = __riscv_vslide1down_mu(__riscv_vreinterpret_b64(vodd), \
                                __riscv_vreinterpret_i64m1(row##6), \
                                __riscv_vreinterpret_i64m1(row##2), 0, VL); \
                                              /* 24 25 26 27 | 64 65 66 67 */ \
  r37h = __riscv_vslide1down_mu(__riscv_vreinterpret_b64(vodd), \
                                __riscv_vreinterpret_i64m1(row##7), \
                                __riscv_vreinterpret_i64m1(row##3), 0, VL); \
                                              /* 34 35 36 37 | 74 75 76 77 */ \
  \
  VL = __riscv_vsetvlmax_e32m1(); \
  c23e = __riscv_vslide1down_mu(__riscv_vreinterpret_b32(vodd), \
                                __riscv_vreinterpret_i32m1(r26l), \
                                __riscv_vreinterpret_i32m1(r04l), 0, VL); \
                                          /* 02 03 | 22 23 | 42 43 | 62 63 */ \
  c23o = __riscv_vslide1down_mu(__riscv_vreinterpret_b32(vodd), \
                                __riscv_vreinterpret_i32m1(r37l), \
                                __riscv_vreinterpret_i32m1(r15l), 0, VL); \
                                          /* 12 13 | 32 33 | 52 53 | 72 73 */ \
  c67e = __riscv_vslide1down_mu(__riscv_vreinterpret_b32(vodd), \
                                __riscv_vreinterpret_i32m1(r26h), \
                                __riscv_vreinterpret_i32m1(r04h), 0, VL); \
                                          /* 06 07 | 26 27 | 46 47 | 66 67 */ \
  c67o = __riscv_vslide1down_mu(__riscv_vreinterpret_b32(vodd), \
                                __riscv_vreinterpret_i32m1(r37h), \
                                __riscv_vreinterpret_i32m1(r15h), 0, VL); \
                                          /* 16 17 | 36 37 | 56 57 | 76 77 */ \
  c01e = __riscv_vslide1up_mu(__riscv_vreinterpret_b32(veven), \
                              __riscv_vreinterpret_i32m1(r04l), \
                              __riscv_vreinterpret_i32m1(r26l), 0, VL); \
                                          /* 00 01 | 20 21 | 40 41 | 60 61 */ \
  c01o = __riscv_vslide1up_mu(__riscv_vreinterpret_b32(veven), \
                              __riscv_vreinterpret_i32m1(r15l), \
                              __riscv_vreinterpret_i32m1(r37l), 0, VL); \
                                          /* 10 11 | 30 31 | 50 51 | 70 71 */ \
  c45e = __riscv_vslide1up_mu(__riscv_vreinterpret_b32(veven), \
                              __riscv_vreinterpret_i32m1(r04h), \
                              __riscv_vreinterpret_i32m1(r26h), 0, VL); \
                                          /* 04 05 | 24 25 | 44 45 | 64 65 */ \
  c45o = __riscv_vslide1up_mu(__riscv_vreinterpret_b32(veven), \
                              __riscv_vreinterpret_i32m1(r15h), \
                              __riscv_vreinterpret_i32m1(r37h), 0, VL); \
                                          /* 14 15 | 34 35 | 54 55 | 74 75 */ \
  \
  VL = __riscv_vsetvlmax_e16m1(); \
  col##0 = __riscv_vslide1up_mu(__riscv_vreinterpret_b16(veven), \
                                __riscv_vreinterpret_i16m1(c01e), \
                                __riscv_vreinterpret_i16m1(c01o), 0, VL); \
                                                /* 00 10 20 30 40 50 60 70 */ \
  col##2 = __riscv_vslide1up_mu(__riscv_vreinterpret_b16(veven), \
                                __riscv_vreinterpret_i16m1(c23e), \
                                __riscv_vreinterpret_i16m1(c23o), 0, VL); \
                                                /* 02 12 22 32 42 52 62 72 */ \
  col##4 = __riscv_vslide1up_mu(__riscv_vreinterpret_b16(veven), \
                                __riscv_vreinterpret_i16m1(c45e), \
                                __riscv_vreinterpret_i16m1(c45o), 0, VL); \
                                                /* 04 14 24 34 44 54 64 74 */ \
  col##6 = __riscv_vslide1up_mu(__riscv_vreinterpret_b16(veven), \
                                __riscv_vreinterpret_i16m1(c67e), \
                                __riscv_vreinterpret_i16m1(c67o), 0, VL); \
                                                /* 06 16 26 36 46 56 66 76 */ \
  col##1 = __riscv_vslide1down_mu(__riscv_vreinterpret_b16(vodd), \
                                  __riscv_vreinterpret_i16m1(c01o), \
                                  __riscv_vreinterpret_i16m1(c01e), 0, VL); \
                                                /* 01 11 21 31 41 51 61 71 */ \
  col##3 = __riscv_vslide1down_mu(__riscv_vreinterpret_b16(vodd), \
                                  __riscv_vreinterpret_i16m1(c23o), \
                                  __riscv_vreinterpret_i16m1(c23e), 0, VL); \
                                                /* 03 13 23 33 43 53 63 73 */ \
  col##5 = __riscv_vslide1down_mu(__riscv_vreinterpret_b16(vodd), \
                                  __riscv_vreinterpret_i16m1(c45o), \
                                  __riscv_vreinterpret_i16m1(c45e), 0, VL); \
                                                /* 05 15 25 35 45 55 65 75 */ \
  col##7 = __riscv_vslide1down_mu(__riscv_vreinterpret_b16(vodd), \
                                  __riscv_vreinterpret_i16m1(c67o), \
                                  __riscv_vreinterpret_i16m1(c67e), 0, VL); \
                                                /* 07 17 27 37 47 57 67 77 */ \
}

#define DO_IDCT(in) { \
  /* Even part */ \
  tmp10 = __riscv_vadd_vv_i16m1(in##0, in##4, vl); \
  tmp11 = __riscv_vsub_vv_i16m1(in##0, in##4, vl); \
  \
  tmp13 = __riscv_vadd_vv_i16m1(in##2, in##6, vl); \
  tmp12 = __riscv_vsub_vv_i16m1(in##2, in##6, vl); \
  tmp12_32 = __riscv_vwmul_vx_i32m2(tmp12, FIX_1_414, vl); \
  tmp12 = __riscv_vnsra_wx_i16m1(tmp12_32, CONST_BITS, vl); \
  tmp12 = __riscv_vsub_vv_i16m1(tmp12, tmp13, vl); \
  \
  tmp0 = __riscv_vadd_vv_i16m1(tmp10, tmp13, vl); \
  tmp3 = __riscv_vsub_vv_i16m1(tmp10, tmp13, vl); \
  tmp1 = __riscv_vadd_vv_i16m1(tmp11, tmp12, vl); \
  tmp2 = __riscv_vsub_vv_i16m1(tmp11, tmp12, vl); \
  \
  /* Odd part */ \
  z13 = __riscv_vadd_vv_i16m1(in##5, in##3, vl); \
  z10 = __riscv_vsub_vv_i16m1(in##5, in##3, vl); \
  z11 = __riscv_vadd_vv_i16m1(in##1, in##7, vl); \
  z12 = __riscv_vsub_vv_i16m1(in##1, in##7, vl); \
  \
  tmp11 = __riscv_vsub_vv_i16m1(z11, z13, vl); \
  tmp11_32 = __riscv_vwmul_vx_i32m2(tmp11, FIX_1_414, vl); \
  tmp11 = __riscv_vnsra_wx_i16m1(tmp11_32, CONST_BITS, vl); \
  \
  tmp7 = __riscv_vadd_vv_i16m1(z11, z13, vl); \
  \
  z5 = __riscv_vadd_vv_i16m1(z10, z12, vl); \
  z5_32 = __riscv_vwmul_vx_i32m2(z5, FIX_1_847, vl); \
  z5 = __riscv_vnsra_wx_i16m1(z5_32, CONST_BITS, vl); \
  \
  tmp10_32 = __riscv_vwmul_vx_i32m2(z12, FIX_1_082, vl); \
  tmp10 = __riscv_vnsra_wx_i16m1(tmp10_32, CONST_BITS, vl); \
  tmp10 = __riscv_vsub_vv_i16m1(tmp10, z5, vl); \
  tmp12_32 = __riscv_vwmul_vx_i32m2(z10, -FIX_2_613, vl); \
  tmp12 = __riscv_vnsra_wx_i16m1(tmp12_32, CONST_BITS, vl); \
  tmp12 = __riscv_vadd_vv_i16m1(z5, tmp12, vl); \
  \
  tmp6 = __riscv_vsub_vv_i16m1(tmp12, tmp7, vl); \
  tmp5 = __riscv_vsub_vv_i16m1(tmp11, tmp6, vl); \
  tmp4 = __riscv_vadd_vv_i16m1(tmp10, tmp5, vl); \
}

void idct_ifast(void *dct_table, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col, JSAMPROW sample_range_limit)
{
  IFAST_MULT_TYPE *quantptr = (short*)dct_table;
  vuint8mf2_t dst0, dst1, dst2, dst3, dst4, dst5, dst6, dst7;
  vint16m1_t row0, row1, row2, row3, row4, row5, row6, row7,
    col0, col1, col2, col3, col4, col5, col6, col7,
    quant0, quant1, quant2, quant3, quant4, quant5, quant6, quant7,
    tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp10, tmp11, tmp12, tmp13,
    z5, z10, z11, z12, z13,
    out0, out1, out2, out3, out4, out5, out6, out7;
  vint32m2_t tmp10_32, tmp11_32, tmp12_32, z5_32;

  /* The minimum register width (VLEN) for standard CPUs in RVV 1.0 is
   * 128 bits.  Thus, this should always be 8.
   */
  size_t vl = __riscv_vsetvl_e16m1(DCTSIZE);

  /* Pass 1: process columns from input, store into work array. */

  /* Load row vectors. */
  row0 = __riscv_vle16_v_i16m1(coef_block + 0 * DCTSIZE, vl);
  row1 = __riscv_vle16_v_i16m1(coef_block + 1 * DCTSIZE, vl);
  row2 = __riscv_vle16_v_i16m1(coef_block + 2 * DCTSIZE, vl);
  row3 = __riscv_vle16_v_i16m1(coef_block + 3 * DCTSIZE, vl);
  row4 = __riscv_vle16_v_i16m1(coef_block + 4 * DCTSIZE, vl);
  row5 = __riscv_vle16_v_i16m1(coef_block + 5 * DCTSIZE, vl);
  row6 = __riscv_vle16_v_i16m1(coef_block + 6 * DCTSIZE, vl);
  row7 = __riscv_vle16_v_i16m1(coef_block + 7 * DCTSIZE, vl);

  /* Load quantization table. */
  quant0 = __riscv_vle16_v_i16m1(quantptr + 0 * DCTSIZE, vl);
  quant1 = __riscv_vle16_v_i16m1(quantptr + 1 * DCTSIZE, vl);
  quant2 = __riscv_vle16_v_i16m1(quantptr + 2 * DCTSIZE, vl);
  quant3 = __riscv_vle16_v_i16m1(quantptr + 3 * DCTSIZE, vl);
  quant4 = __riscv_vle16_v_i16m1(quantptr + 4 * DCTSIZE, vl);
  quant5 = __riscv_vle16_v_i16m1(quantptr + 5 * DCTSIZE, vl);
  quant6 = __riscv_vle16_v_i16m1(quantptr + 6 * DCTSIZE, vl);
  quant7 = __riscv_vle16_v_i16m1(quantptr + 7 * DCTSIZE, vl);

  row0 = __riscv_vmul_vv_i16m1(row0, quant0, vl);
  row1 = __riscv_vmul_vv_i16m1(row1, quant1, vl);
  row2 = __riscv_vmul_vv_i16m1(row2, quant2, vl);
  row3 = __riscv_vmul_vv_i16m1(row3, quant3, vl);
  row4 = __riscv_vmul_vv_i16m1(row4, quant4, vl);
  row5 = __riscv_vmul_vv_i16m1(row5, quant5, vl);
  row6 = __riscv_vmul_vv_i16m1(row6, quant6, vl);
  row7 = __riscv_vmul_vv_i16m1(row7, quant7, vl);

  DO_IDCT(row);

  out0 = __riscv_vadd_vv_i16m1(tmp0, tmp7, vl);
  out7 = __riscv_vsub_vv_i16m1(tmp0, tmp7, vl);
  out1 = __riscv_vadd_vv_i16m1(tmp1, tmp6, vl);
  out6 = __riscv_vsub_vv_i16m1(tmp1, tmp6, vl);
  out2 = __riscv_vadd_vv_i16m1(tmp2, tmp5, vl);
  out5 = __riscv_vsub_vv_i16m1(tmp2, tmp5, vl);
  out4 = __riscv_vadd_vv_i16m1(tmp3, tmp4, vl);
  out3 = __riscv_vsub_vv_i16m1(tmp3, tmp4, vl);

  /* Pass 2: process rows from work array, store into output array. */

  /* Transpose row vectors to column vectors. */
  TRANSPOSE_8x8(out, col);

  DO_IDCT(col);

  out0 = __riscv_vadd_vv_i16m1(tmp0, tmp7, vl);
  out7 = __riscv_vsub_vv_i16m1(tmp0, tmp7, vl);
  out1 = __riscv_vadd_vv_i16m1(tmp1, tmp6, vl);
  out6 = __riscv_vsub_vv_i16m1(tmp1, tmp6, vl);
  out2 = __riscv_vadd_vv_i16m1(tmp2, tmp5, vl);
  out5 = __riscv_vsub_vv_i16m1(tmp2, tmp5, vl);
  out4 = __riscv_vadd_vv_i16m1(tmp3, tmp4, vl);
  out3 = __riscv_vsub_vv_i16m1(tmp3, tmp4, vl);

  /* Transpose column vectors back to row vectors. */
  TRANSPOSE_8x8(out, out);

  out0 = __riscv_vsra_vx_i16m1(out0, PASS1_BITS + 3, vl);
  out1 = __riscv_vsra_vx_i16m1(out1, PASS1_BITS + 3, vl);
  out2 = __riscv_vsra_vx_i16m1(out2, PASS1_BITS + 3, vl);
  out3 = __riscv_vsra_vx_i16m1(out3, PASS1_BITS + 3, vl);
  out4 = __riscv_vsra_vx_i16m1(out4, PASS1_BITS + 3, vl);
  out5 = __riscv_vsra_vx_i16m1(out5, PASS1_BITS + 3, vl);
  out6 = __riscv_vsra_vx_i16m1(out6, PASS1_BITS + 3, vl);
  out7 = __riscv_vsra_vx_i16m1(out7, PASS1_BITS + 3, vl);

  out0 = __riscv_vadd_vx_i16m1(out0, CENTERJSAMPLE, vl);
  out0  = __riscv_vmax_vx_i16m1(out0, 0, vl);
  out0 = __riscv_vmin_vx_i16m1(out0, MAXJSAMPLE, vl);

  out1 = __riscv_vadd_vx_i16m1(out1, CENTERJSAMPLE, vl);
  out1  = __riscv_vmax_vx_i16m1(out1, 0, vl);
  out1 = __riscv_vmin_vx_i16m1(out1, MAXJSAMPLE, vl);

  out2 = __riscv_vadd_vx_i16m1(out2, CENTERJSAMPLE, vl);
  out2  = __riscv_vmax_vx_i16m1(out2, 0, vl);
  out2 = __riscv_vmin_vx_i16m1(out2, MAXJSAMPLE, vl);

  out3 = __riscv_vadd_vx_i16m1(out3, CENTERJSAMPLE, vl);
  out3  = __riscv_vmax_vx_i16m1(out3, 0, vl);
  out3 = __riscv_vmin_vx_i16m1(out3, MAXJSAMPLE, vl);

  out4 = __riscv_vadd_vx_i16m1(out4, CENTERJSAMPLE, vl);
  out4  = __riscv_vmax_vx_i16m1(out4, 0, vl);
  out4 = __riscv_vmin_vx_i16m1(out4, MAXJSAMPLE, vl);

  out5 = __riscv_vadd_vx_i16m1(out5, CENTERJSAMPLE, vl);
  out5  = __riscv_vmax_vx_i16m1(out5, 0, vl);
  out5 = __riscv_vmin_vx_i16m1(out5, MAXJSAMPLE, vl);

  out6 = __riscv_vadd_vx_i16m1(out6, CENTERJSAMPLE, vl);
  out6  = __riscv_vmax_vx_i16m1(out6, 0, vl);
  out6 = __riscv_vmin_vx_i16m1(out6, MAXJSAMPLE, vl);

  out7 = __riscv_vadd_vx_i16m1(out7, CENTERJSAMPLE, vl);
  out7  = __riscv_vmax_vx_i16m1(out7, 0, vl);
  out7 = __riscv_vmin_vx_i16m1(out7, MAXJSAMPLE, vl);

  dst0 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out0, 0, vl));
  dst1 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out1, 0, vl));
  dst2 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out2, 0, vl));
  dst3 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out3, 0, vl));
  dst4 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out4, 0, vl));
  dst5 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out5, 0, vl));
  dst6 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out6, 0, vl));
  dst7 =
    __riscv_vreinterpret_v_i8mf2_u8mf2(__riscv_vnsra_wx_i8mf2(out7, 0, vl));

  __riscv_vse8_v_u8mf2(output_buf[0] + output_col, dst0, vl);
  __riscv_vse8_v_u8mf2(output_buf[1] + output_col, dst1, vl);
  __riscv_vse8_v_u8mf2(output_buf[2] + output_col, dst2, vl);
  __riscv_vse8_v_u8mf2(output_buf[3] + output_col, dst3, vl);
  __riscv_vse8_v_u8mf2(output_buf[4] + output_col, dst4, vl);
  __riscv_vse8_v_u8mf2(output_buf[5] + output_col, dst5, vl);
  __riscv_vse8_v_u8mf2(output_buf[6] + output_col, dst6, vl);
  __riscv_vse8_v_u8mf2(output_buf[7] + output_col, dst7, vl);
}
