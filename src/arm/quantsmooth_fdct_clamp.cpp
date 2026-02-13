#include <arm_neon.h>
#include <stdint.h>

#define DCTSIZE 8
#define DCTSIZE2 64

void quantsmooth_fdct_clamp(short* coef, const unsigned short* quantval, const float* buf, int n) {
    for (int y = 0; y < n; y++) {
        int16x8_t v0, v1, v2, v3;
        float32x4_t f0, f2, f3, f4, f5;
        
        v0 = vld1q_s16(&coef[y * n]);
        v2 = vld1q_s16((int16_t*)&quantval[y * n + DCTSIZE2]);
        v3 = vaddq_s16(vshrn_high_n_s32(vshrn_n_s32(vmull_s16(vget_low_s16(v0), vget_low_s16(v2)), 16),vmull_high_s16(v0, v2),16),v0);
        v2 = vld1q_s16((int16_t*)&quantval[y * n + DCTSIZE2 * 2]);
        v1 = vld1q_s16((int16_t*)&quantval[y * n]);
        v2 = vqrdmulhq_s16(vnegq_s16(v3), v2);
        v0 = vmulq_s16(v2, v1);
        
        f3 = vdupq_n_f32(0.5f);
        f5 = vnegq_f32(f3);
#define M1(f0, x) \
	f4 = vld1q_f32(&buf[y * n + x]); \
	f0 = vaddq_f32(f4, vbslq_f32(vcltq_f32(f4, vdupq_n_f32(0)), f5, f3));
		M1(f0, 0) M1(f2, 4)
#undef M1
		v2 = vcombine_s16(vmovn_s32(vcvtq_s32_f32(f0)), vmovn_s32(vcvtq_s32_f32(f2)));
		v3 = vhaddq_s16(v1, vreinterpretq_s16_u16(vcgeq_s16(v0, vdupq_n_s16(0))));
		v2 = vminq_s16(v2, vaddq_s16(v0, v3));
		v3 = vhaddq_s16(v1, vreinterpretq_s16_u16(vcleq_s16(v0, vdupq_n_s16(0))));
		v2 = vmaxq_s16(v2, vsubq_s16(v0, v3));
		vst1q_s16((int16_t*)&coef[y * n], v2);
    }
}
