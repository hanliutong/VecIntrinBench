#include <stdint.h>

void zlib_slide_hash(uint16_t *table, uint32_t entries, uint16_t wsize) {
    for (uint32_t i = 0; i < entries; i++) {
        uint16_t m = table[i];
        table[i] = (m >= wsize) ? (m - wsize) : 0;
    }
}
