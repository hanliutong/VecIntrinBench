#include <riscv_vector.h>
#include <stdint.h>

#define DCTSIZE 8
#define CENTERJSAMPLE 128

void quantsmooth_predict(const unsigned char* image, const unsigned char* image2,
                          int stride, float* fbuf, int n) {
    for (int y = 0; y < n; y++) {
        vuint8mf2_t h0, h1;
        vuint16m1_t sumA, sumB, v0, v1;
        vfloat32m2_t v5, scale;
        vuint32m2_t sumAA, sumAB;
        vbool16_t mask;
#define M1(xx, yy) \
	h0 = __riscv_vle8_v_u8mf2(&image2[(y + yy) * stride + xx], 8); \
	h1 = __riscv_vle8_v_u8mf2(&image[(y + yy) * stride + xx], 8); \
	sumA = __riscv_vwaddu_wv_u16m1(sumA, h0, 8); \
	sumB = __riscv_vwaddu_wv_u16m1(sumB, h1, 8); \
	v0 = __riscv_vwmulu_vv_u16m1(h0, h0, 8); \
	v1 = __riscv_vwmulu_vv_u16m1(h0, h1, 8); \
	sumAA = __riscv_vwaddu_wv_u32m2(sumAA, v0, 8); \
	sumAB = __riscv_vwaddu_wv_u32m2(sumAB, v1, 8);
#define M2 \
	sumA = __riscv_vadd_vv_u16m1(sumA, sumA, 8); \
	sumB = __riscv_vadd_vv_u16m1(sumB, sumB, 8); \
	sumAA = __riscv_vadd_vv_u32m2(sumAA, sumAA, 8); \
	sumAB = __riscv_vadd_vv_u32m2(sumAB, sumAB, 8);
			h0 = __riscv_vle8_v_u8mf2(&image2[y * stride], 8);
			h1 = __riscv_vle8_v_u8mf2(&image[y * stride], 8);
			sumA = __riscv_vzext_vf2_u16m1(h0, 8);
			sumB = __riscv_vzext_vf2_u16m1(h1, 8);
			sumAA = __riscv_vwcvtu_x_x_v_u32m2(__riscv_vwmulu_vv_u16m1(h0, h0, 8), 8);
			sumAB = __riscv_vwcvtu_x_x_v_u32m2(__riscv_vwmulu_vv_u16m1(h0, h1, 8), 8);
			M2 M1(0, -1) M1(-1, 0) M1(1, 0) M1(0, 1)
			M2 M1(-1, -1) M1(1, -1) M1(-1, 1) M1(1, 1)
#undef M2
#undef M1
        sumAA = __riscv_vsll_vx_u32m2(sumAA, 4, 8);
        sumAB = __riscv_vsll_vx_u32m2(sumAB, 4, 8);
        sumAA = __riscv_vsub_vv_u32m2(sumAA, __riscv_vwmulu_vv_u32m2(sumA, sumA, 8), 8);
        sumAB = __riscv_vsub_vv_u32m2(sumAB, __riscv_vwmulu_vv_u32m2(sumA, sumB, 8), 8);
        mask = __riscv_vmsne_vx_u32m2_b16(sumAA, 0, 8);
        scale = __riscv_vfdiv_vv_f32m2_m(mask,
                        __riscv_vfcvt_f_x_v_f32m2(__riscv_vreinterpret_v_u32m2_i32m2(sumAB), 8),
                        __riscv_vfcvt_f_x_v_f32m2(__riscv_vreinterpret_v_u32m2_i32m2(sumAA), 8), 8);
        scale = __riscv_vfmerge_vfm_f32m2(scale, 0, __riscv_vmnot_m_b16(mask, 8), 8);
        scale = __riscv_vfmax_vf_f32m2(scale, -16.0f, 8);
        scale = __riscv_vfmin_vf_f32m2(scale, 16.0f, 8);
        v0 = __riscv_vzext_vf2_u16m1(
                        __riscv_vle8_v_u8mf2(&image2[y * stride], 8), 8);
        v0 = __riscv_vsll_vx_u16m1(v0, 4, 8);
        v5 = __riscv_vfcvt_f_x_v_f32m2(__riscv_vreinterpret_v_u32m2_i32m2(
                        __riscv_vwsubu_vv_u32m2(v0, sumA, 8)), 8);
        v5 = __riscv_vfmacc_vv_f32m2(__riscv_vfwcvt_f_xu_v_f32m2(sumB, 8), v5, scale, 8);
        v5 = __riscv_vfmul_vf_f32m2(v5, 1.0f / 16, 8); // divN
        v5 = __riscv_vfmax_vf_f32m2(v5, 0, 8);
        v5 = __riscv_vfsub_vf_f32m2(v5, CENTERJSAMPLE, 8);
        v5 = __riscv_vfmin_vf_f32m2(v5, CENTERJSAMPLE, 8);
        __riscv_vse32_v_f32m2(fbuf + y * n, v5, 8);
        }
}
