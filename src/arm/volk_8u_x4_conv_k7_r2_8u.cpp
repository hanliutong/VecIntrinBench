#include <arm_neon.h>

void volk_8u_x4_conv_k7_r2_8u(unsigned char* Y, unsigned char* X, unsigned char* syms, unsigned char* dec, unsigned int framebits, unsigned int excess, unsigned char* Branchtab)
{
    unsigned int i;
    for (i = 0; i < framebits + excess; i++) {
        unsigned char* tmp;
        unsigned int* dec_int = (unsigned int*)dec;
        uint8x16_t a100, a101, a103, a104, a105, a108, a109, a76, a78, a79, a82, a84, a85,
            a86, a89, a90, d10, d11, d12, d9, m23, m24, m25, m26, m27, m28, m29, m30, s18,
            s19, s24, s25, t14, t15, t17, t18;
        uint16x8_t high_bits;
        uint32x4_t paired16;
        uint8x16_t paired32;
        uint8x8_t left, right;
        uint8x8x2_t both;
        s18 = ((uint8x16_t*)X)[0];
        s19 = ((uint8x16_t*)X)[2];
        a76 = vdupq_n_u8(syms[2 * i]);
        a78 = ((uint8x16_t*)Branchtab)[0];
        a79 = veorq_u8(a76, a78);
        a82 = vdupq_n_u8(syms[2 * i + 1]);
        a84 = ((uint8x16_t*)Branchtab)[2];
        a85 = veorq_u8(a82, a84);
        a86 = vrhaddq_u8(a79, a85);
        t14 = vshrq_n_u8(a86, 2);
        t15 = vqsubq_u8(vdupq_n_u8(63), t14);
        m23 = vqaddq_u8(s18, t14);
        m24 = vqaddq_u8(s19, t15);
        m25 = vqaddq_u8(s18, t15);
        m26 = vqaddq_u8(s19, t14);
        a89 = vminq_u8(m24, m23);
        d9 = vceqq_u8(a89, m24);
        a90 = vminq_u8(m26, m25);
        d10 = vceqq_u8(a90, m26);
        high_bits = vreinterpretq_u16_u8(vshrq_n_u8(d9, 7));
        paired16 = vreinterpretq_u32_u16(vsraq_n_u16(high_bits, high_bits, 6));
        paired32 = vreinterpretq_u8_u32(vsraq_n_u32(paired16, paired16, 12));
        dec_int[2 * i] = ((unsigned int)vgetq_lane_u8(paired32, 0) << 0) |
                         ((unsigned int)vgetq_lane_u8(paired32, 4) << 8) |
                         ((unsigned int)vgetq_lane_u8(paired32, 8) << 16) |
                         ((unsigned int)vgetq_lane_u8(paired32, 12) << 24);
        high_bits = vreinterpretq_u16_u8(vshrq_n_u8(d10, 7));
        paired16 = vreinterpretq_u32_u16(vsraq_n_u16(high_bits, high_bits, 6));
        paired32 = vreinterpretq_u8_u32(vsraq_n_u32(paired16, paired16, 12));
        dec_int[2 * i] |= ((unsigned int)vgetq_lane_u8(paired32, 0) << 1) |
                          ((unsigned int)vgetq_lane_u8(paired32, 4) << 9) |
                          ((unsigned int)vgetq_lane_u8(paired32, 8) << 17) |
                          ((unsigned int)vgetq_lane_u8(paired32, 12) << 25);
        left = vget_low_u8(a89);
        right = vget_low_u8(a90);
        both = vzip_u8(left, right);
        ((uint8x16_t*)Y)[0] = vcombine_u8(both.val[0], both.val[1]);
        left = vget_high_u8(a89);
        right = vget_high_u8(a90);
        both = vzip_u8(left, right);
        ((uint8x16_t*)Y)[1] = vcombine_u8(both.val[0], both.val[1]);
        s24 = ((uint8x16_t*)X)[1];
        s25 = ((uint8x16_t*)X)[3];
        a100 = ((uint8x16_t*)Branchtab)[1];
        a101 = veorq_u8(a76, a100);
        a103 = ((uint8x16_t*)Branchtab)[3];
        a104 = veorq_u8(a82, a103);
        a105 = vrhaddq_u8(a101, a104);
        t17 = vshrq_n_u8(a105, 2);
        t18 = vqsubq_u8(vdupq_n_u8(63), t17);
        m27 = vqaddq_u8(s24, t17);
        m28 = vqaddq_u8(s25, t18);
        m29 = vqaddq_u8(s24, t18);
        m30 = vqaddq_u8(s25, t17);
        a108 = vminq_u8(m28, m27);
        d11 = vceqq_u8(a108, m28);
        a109 = vminq_u8(m30, m29);
        d12 = vceqq_u8(a109, m30);
        high_bits = vreinterpretq_u16_u8(vshrq_n_u8(d11, 7));
        paired16 = vreinterpretq_u32_u16(vsraq_n_u16(high_bits, high_bits, 6));
        paired32 = vreinterpretq_u8_u32(vsraq_n_u32(paired16, paired16, 12));
        dec_int[2 * i + 1] = ((unsigned int)vgetq_lane_u8(paired32, 0) << 0) |
                             ((unsigned int)vgetq_lane_u8(paired32, 4) << 8) |
                             ((unsigned int)vgetq_lane_u8(paired32, 8) << 16) |
                             ((unsigned int)vgetq_lane_u8(paired32, 12) << 24);
        high_bits = vreinterpretq_u16_u8(vshrq_n_u8(d12, 7));
        paired16 = vreinterpretq_u32_u16(vsraq_n_u16(high_bits, high_bits, 6));
        paired32 = vreinterpretq_u8_u32(vsraq_n_u32(paired16, paired16, 12));
        dec_int[2 * i + 1] |= ((unsigned int)vgetq_lane_u8(paired32, 0) << 1) |
                              ((unsigned int)vgetq_lane_u8(paired32, 4) << 9) |
                              ((unsigned int)vgetq_lane_u8(paired32, 8) << 17) |
                              ((unsigned int)vgetq_lane_u8(paired32, 12) << 25);
        left = vget_low_u8(a108);
        right = vget_low_u8(a109);
        both = vzip_u8(left, right);
        ((uint8x16_t*)Y)[2] = vcombine_u8(both.val[0], both.val[1]);
        left = vget_high_u8(a108);
        right = vget_high_u8(a109);
        both = vzip_u8(left, right);
        ((uint8x16_t*)Y)[3] = vcombine_u8(both.val[0], both.val[1]);
        uint8x16_t m5, m6;
        m5 = ((uint8x16_t*)Y)[0];
        m5 = vminq_u8(m5, ((uint8x16_t*)Y)[1]);
        m5 = vminq_u8(m5, ((uint8x16_t*)Y)[2]);
        m5 = vminq_u8(m5, ((uint8x16_t*)Y)[3]);
        uint8x8_t m7;
        m7 = vpmin_u8(vget_low_u8(m5), vget_high_u8(m5));
        m7 = vpmin_u8(m7, m7);
        m7 = vpmin_u8(m7, m7);
        m7 = vpmin_u8(m7, m7);
        m6 = vcombine_u8(m7, m7);
        ((uint8x16_t*)Y)[0] = vqsubq_u8(((uint8x16_t*)Y)[0], m6);
        ((uint8x16_t*)Y)[1] = vqsubq_u8(((uint8x16_t*)Y)[1], m6);
        ((uint8x16_t*)Y)[2] = vqsubq_u8(((uint8x16_t*)Y)[2], m6);
        ((uint8x16_t*)Y)[3] = vqsubq_u8(((uint8x16_t*)Y)[3], m6);
        tmp = X;
        X = Y;
        Y = tmp;
    }
}