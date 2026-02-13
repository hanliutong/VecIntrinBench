#include <stdint.h>
#include <arm_neon.h>

static inline uint64_t ctz64(uint64_t value) {
    if (value == 0)
        return 64;
    uint64_t count = 0;
    while ((value & 1) == 0) {
        value >>= 1;
        count++;
    }
    return count;
}

uint32_t zlib_compare256(const uint8_t *src0, const uint8_t *src1) {
    uint32_t len = 0;

    do {
        uint8x16_t a, b, cmp;
        uint64_t lane;

        a = vld1q_u8(src0);
        b = vld1q_u8(src1);

        cmp = veorq_u8(a, b);

        lane = vgetq_lane_u64(vreinterpretq_u64_u8(cmp), 0);
        if (lane)
            return len + ctz64(lane) / 8;
        len += 8;
        lane = vgetq_lane_u64(vreinterpretq_u64_u8(cmp), 1);
        if (lane)
            return len + ctz64(lane) / 8;
        len += 8;

        src0 += 16, src1 += 16;
    } while (len < 256);

    return 256;
}
