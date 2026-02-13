#include <riscv_vector.h>
#include <stdint.h>

#define DCTSIZE 8
#define DCTSIZE2 64

#define SET_VXRM(x)
#define RVV_VXRM(x) __RISCV_VXRM_##x,

#define RVV_NORTZ 1
#define __riscv_vfncvt_rtz_x_f_w_i16m1 __riscv_vfncvt_x_f_w_i16m1

#define RNU 0

void quantsmooth_fdct_clamp(short* coef, const unsigned short* quantval, const float* buf, int n) {
    unsigned vl = __riscv_vsetvl_e16m1(DCTSIZE2);
    SET_VXRM(0);
    
    for (int x = 0; x < DCTSIZE2; x += vl) {
        vint16m1_t v0, v1, v2, v3;
        vfloat32m2_t f4;
        
        v0 = __riscv_vle16_v_i16m1(&coef[x], vl);
        v2 = __riscv_vle16_v_i16m1((int16_t*)&quantval[x + DCTSIZE2], vl);
        v3 = __riscv_vadd_vv_i16m1(__riscv_vmulh_vv_i16m1(v2, v0, vl), v0, vl);
        v2 = __riscv_vle16_v_i16m1((int16_t*)&quantval[x + DCTSIZE2 * 2], vl);
        v1 = __riscv_vle16_v_i16m1((int16_t*)&quantval[x], vl);
        v2 = __riscv_vsmul_vv_i16m1(__riscv_vneg_v_i16m1(v3, vl), v2, RVV_VXRM(RNU) vl);
        v0 = __riscv_vmul_vv_i16m1(v2, v1, vl);
        
        f4 = __riscv_vle32_v_f32m2(&buf[x], vl);
        v2 = __riscv_vfncvt_rtz_x_f_w_i16m1(f4, vl);
        
        v3 = __riscv_vadc_vxm_i16m1(v1, -1, __riscv_vmslt_vx_i16m1_b16(v0, 0, vl), vl);
        v3 = __riscv_vsra_vx_i16m1(v3, 1, vl);
        v2 = __riscv_vmin_vv_i16m1(v2, __riscv_vadd_vv_i16m1(v0, v3, vl), vl);
        
        v3 = __riscv_vsbc_vxm_i16m1(v1, 0, __riscv_vmsle_vx_i16m1_b16(v0, 0, vl), vl);
        v3 = __riscv_vsra_vx_i16m1(v3, 1, vl);
        v2 = __riscv_vmax_vv_i16m1(v2, __riscv_vsub_vv_i16m1(v0, v3, vl), vl);
        
        __riscv_vse16_v_i16m1(&coef[x], v2, vl);
    }
}
