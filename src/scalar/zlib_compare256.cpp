#include <stdint.h>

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

static inline uint64_t memread_8(const uint8_t *ptr) {
    uint64_t val;
    __builtin_memcpy(&val, ptr, sizeof(val));
    return val;
}

uint32_t zlib_compare256(const uint8_t *src0, const uint8_t *src1) {
    uint32_t len = 0;

    do {
        uint64_t sv = memread_8(src0);
        uint64_t mv = memread_8(src1);
        uint64_t diff = sv ^ mv;
        if (diff) {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
            return len + ctz64(diff) / 8;
#else
            return len + ctz64(__builtin_bswap64(diff)) / 8;
#endif
        }
        src0 += 8, src1 += 8, len += 8;

        sv = memread_8(src0);
        mv = memread_8(src1);
        diff = sv ^ mv;
        if (diff) {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
            return len + ctz64(diff) / 8;
#else
            return len + ctz64(__builtin_bswap64(diff)) / 8;
#endif
        }
        src0 += 8, src1 += 8, len += 8;
    } while (len < 256);

    return 256;
}
