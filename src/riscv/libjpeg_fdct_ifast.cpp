#include <riscv_vector.h>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;

typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;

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

#define F_0_382  98   /* FIX(0.382683433) */
#define F_0_541  139  /* FIX(0.541196100) */
#define F_0_707  181  /* FIX(0.707106781) */
#define F_1_306  334  /* FIX(1.306562965) */

#define CONST_BITS  8

#define DCTSIZE             8
typedef short DCTELEM;

#define DO_FDCT() { \
  /* Even part */ \
  tmp10 = __riscv_vadd_vv_i16m1(tmp0, tmp3, vl); \
  tmp13 = __riscv_vsub_vv_i16m1(tmp0, tmp3, vl); \
  tmp11 = __riscv_vadd_vv_i16m1(tmp1, tmp2, vl); \
  tmp12 = __riscv_vsub_vv_i16m1(tmp1, tmp2, vl); \
  \
  out0 = __riscv_vadd_vv_i16m1(tmp10, tmp11, vl); \
  out4 = __riscv_vsub_vv_i16m1(tmp10, tmp11, vl); \
  \
  z1 = __riscv_vadd_vv_i16m1(tmp12, tmp13, vl); \
  z1_32 = __riscv_vwmul_vx_i32m2(z1, F_0_707, vl); \
  z1 = __riscv_vnsra_wx_i16m1(z1_32, CONST_BITS, vl); \
  \
  out2 = __riscv_vadd_vv_i16m1(tmp13, z1, vl); \
  out6 = __riscv_vsub_vv_i16m1(tmp13, z1, vl); \
  \
  /* Odd part */ \
  tmp10 = __riscv_vadd_vv_i16m1(tmp4, tmp5, vl); \
  tmp11 = __riscv_vadd_vv_i16m1(tmp5, tmp6, vl); \
  tmp12 = __riscv_vadd_vv_i16m1(tmp6, tmp7, vl); \
  \
  z5 = __riscv_vsub_vv_i16m1(tmp10, tmp12, vl); \
  z5_32 = __riscv_vwmul_vx_i32m2(z5, F_0_382, vl); \
  z5 = __riscv_vnsra_wx_i16m1(z5_32, CONST_BITS, vl); \
  z2_32 = __riscv_vwmul_vx_i32m2(tmp10, F_0_541, vl); \
  z2 = __riscv_vnsra_wx_i16m1(z2_32, CONST_BITS, vl); \
  z2 = __riscv_vadd_vv_i16m1(z2, z5, vl); \
  z4_32 = __riscv_vwmul_vx_i32m2(tmp12, F_1_306, vl); \
  z4 = __riscv_vnsra_wx_i16m1(z4_32, CONST_BITS, vl); \
  z4 = __riscv_vadd_vv_i16m1(z4, z5, vl); \
  z3_32 = __riscv_vwmul_vx_i32m2(tmp11, F_0_707, vl); \
  z3 = __riscv_vnsra_wx_i16m1(z3_32, CONST_BITS, vl); \
  \
  z11 = __riscv_vadd_vv_i16m1(tmp7, z3, vl); \
  z13 = __riscv_vsub_vv_i16m1(tmp7, z3, vl); \
  \
  out5 = __riscv_vadd_vv_i16m1(z13, z2, vl); \
  out3 = __riscv_vsub_vv_i16m1(z13, z2, vl); \
  out1 = __riscv_vadd_vv_i16m1(z11, z4, vl); \
  out7 = __riscv_vsub_vv_i16m1(z11, z4, vl); \
}

void fdct_ifast(DCTELEM *data)
{
  vint16m1_t row0, row1, row2, row3, row4, row5, row6, row7,
    col0, col1, col2, col3, col4, col5, col6, col7,
    tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp10, tmp11, tmp12, tmp13,
    z1, z2, z3, z4, z5, z11, z13,
    out0, out1, out2, out3, out4, out5, out6, out7;
  vint32m2_t z1_32, z2_32, z3_32, z4_32, z5_32;

  /* The minimum register width (VLEN) for standard CPUs in RVV 1.0 is
   * 128 bits.  Thus, this should always be 8.
   */
  size_t vl = __riscv_vsetvl_e16m1(DCTSIZE);

  /* Pass 1: process rows */

  /* Load row vectors. */
  row0 = __riscv_vle16_v_i16m1(data + 0 * DCTSIZE, vl);
  row1 = __riscv_vle16_v_i16m1(data + 1 * DCTSIZE, vl);
  row2 = __riscv_vle16_v_i16m1(data + 2 * DCTSIZE, vl);
  row3 = __riscv_vle16_v_i16m1(data + 3 * DCTSIZE, vl);
  row4 = __riscv_vle16_v_i16m1(data + 4 * DCTSIZE, vl);
  row5 = __riscv_vle16_v_i16m1(data + 5 * DCTSIZE, vl);
  row6 = __riscv_vle16_v_i16m1(data + 6 * DCTSIZE, vl);
  row7 = __riscv_vle16_v_i16m1(data + 7 * DCTSIZE, vl);

  /* Transpose row vectors to column vectors. */
  TRANSPOSE_8x8(row, col);

  tmp0 = __riscv_vadd_vv_i16m1(col0, col7, vl);
  tmp7 = __riscv_vsub_vv_i16m1(col0, col7, vl);
  tmp1 = __riscv_vadd_vv_i16m1(col1, col6, vl);
  tmp6 = __riscv_vsub_vv_i16m1(col1, col6, vl);
  tmp2 = __riscv_vadd_vv_i16m1(col2, col5, vl);
  tmp5 = __riscv_vsub_vv_i16m1(col2, col5, vl);
  tmp3 = __riscv_vadd_vv_i16m1(col3, col4, vl);
  tmp4 = __riscv_vsub_vv_i16m1(col3, col4, vl);

  DO_FDCT();

  /* Pass 2: process columns */

  /* Transpose column vectors to row vectors. */
  TRANSPOSE_8x8(out, row);

  tmp0 = __riscv_vadd_vv_i16m1(row0, row7, vl);
  tmp7 = __riscv_vsub_vv_i16m1(row0, row7, vl);
  tmp1 = __riscv_vadd_vv_i16m1(row1, row6, vl);
  tmp6 = __riscv_vsub_vv_i16m1(row1, row6, vl);
  tmp2 = __riscv_vadd_vv_i16m1(row2, row5, vl);
  tmp5 = __riscv_vsub_vv_i16m1(row2, row5, vl);
  tmp3 = __riscv_vadd_vv_i16m1(row3, row4, vl);
  tmp4 = __riscv_vsub_vv_i16m1(row3, row4, vl);

  DO_FDCT();

  /* Store row vectors. */
  __riscv_vse16_v_i16m1(data + 0 * DCTSIZE, out0, vl);
  __riscv_vse16_v_i16m1(data + 1 * DCTSIZE, out1, vl);
  __riscv_vse16_v_i16m1(data + 2 * DCTSIZE, out2, vl);
  __riscv_vse16_v_i16m1(data + 3 * DCTSIZE, out3, vl);
  __riscv_vse16_v_i16m1(data + 4 * DCTSIZE, out4, vl);
  __riscv_vse16_v_i16m1(data + 5 * DCTSIZE, out5, vl);
  __riscv_vse16_v_i16m1(data + 6 * DCTSIZE, out6, vl);
  __riscv_vse16_v_i16m1(data + 7 * DCTSIZE, out7, vl);
}