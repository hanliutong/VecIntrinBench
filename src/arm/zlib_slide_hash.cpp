#include <stdint.h>
#include <arm_neon.h>
#include <cstddef>

static inline void vqsubq_u16_x4_x1(uint16x8x4_t &out, uint16x8x4_t in, uint16x8_t v) {
    out.val[0] = vqsubq_u16(in.val[0], v);
    out.val[1] = vqsubq_u16(in.val[1], v);
    out.val[2] = vqsubq_u16(in.val[2], v);
    out.val[3] = vqsubq_u16(in.val[3], v);
}

void zlib_slide_hash(uint16_t *table, uint32_t entries, uint16_t wsize) {
    uint16x8_t v;
    uint16x8x4_t p0, p1;
    size_t n;

    v = vdupq_n_u16(wsize);

    n = entries / 64;
    while (n > 0) {
        p0 = vld1q_u16_x4(table);
        p1 = vld1q_u16_x4(table + 32);
        vqsubq_u16_x4_x1(p0, p0, v);
        vqsubq_u16_x4_x1(p1, p1, v);
        vst1q_u16_x4(table, p0);
        vst1q_u16_x4(table + 32, p1);
        table += 64;
        n--;
    }

    size_t remaining = entries % 64;
    while (remaining >= 8) {
        uint16x8_t data = vld1q_u16(table);
        data = vqsubq_u16(data, v);
        vst1q_u16(table, data);
        table += 8;
        remaining -= 8;
    }

    while (remaining > 0) {
        uint16_t m = *table;
        *table = (m >= wsize) ? (m - wsize) : 0;
        table++;
        remaining--;
    }
}
