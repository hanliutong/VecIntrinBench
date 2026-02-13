#include <cstddef>
#include <cstdint>
#include <arm_neon.h>

static inline int trailing_zeroes(uint64_t input_num) {
    return __builtin_ctzll(input_num);
}

const char16_t *simdutf_find_char16(const char16_t *start, const char16_t *end, char16_t character) {
    if (start >= end)
        return end;

    const size_t step = 8;
    uint16x8_t char_vec = vdupq_n_u16(character);

    uintptr_t misalignment = reinterpret_cast<uintptr_t>(start) % (step * sizeof(char16_t));
    if (misalignment != 0 && misalignment % 2 == 0) {
        size_t adjustment = (step * sizeof(char16_t) - misalignment) / sizeof(char16_t);
        if (size_t(end - start) < adjustment) {
            adjustment = end - start;
        }
        for (size_t i = 0; i < adjustment; ++i) {
            if (start[i] == character) {
                return start + i;
            }
        }
        start += adjustment;
    }

    while (size_t(end - start) >= 4 * step) {
        uint16x8_t data1 = vld1q_u16(reinterpret_cast<const uint16_t *>(start));
        uint16x8_t data2 = vld1q_u16(reinterpret_cast<const uint16_t *>(start) + step);
        uint16x8_t data3 = vld1q_u16(reinterpret_cast<const uint16_t *>(start) + 2 * step);
        uint16x8_t data4 = vld1q_u16(reinterpret_cast<const uint16_t *>(start) + 3 * step);

        uint16x8_t cmp1 = vceqq_u16(data1, char_vec);
        uint16x8_t cmp2 = vceqq_u16(data2, char_vec);
        uint16x8_t cmp3 = vceqq_u16(data3, char_vec);
        uint16x8_t cmp4 = vceqq_u16(data4, char_vec);

        uint64_t mask1 = vget_lane_u64(
            vreinterpret_u64_u16(vshrn_n_u32(vreinterpretq_u32_u16(cmp1), 4)), 0);
        if (mask1 != 0) {
            int index = trailing_zeroes(mask1) / 8;
            return start + index;
        }

        uint64_t mask2 = vget_lane_u64(
            vreinterpret_u64_u16(vshrn_n_u32(vreinterpretq_u32_u16(cmp2), 4)), 0);
        if (mask2 != 0) {
            int index = trailing_zeroes(mask2) / 8;
            return start + index + step;
        }

        uint64_t mask3 = vget_lane_u64(
            vreinterpret_u64_u16(vshrn_n_u32(vreinterpretq_u32_u16(cmp3), 4)), 0);
        if (mask3 != 0) {
            int index = trailing_zeroes(mask3) / 8;
            return start + index + 2 * step;
        }

        uint64_t mask4 = vget_lane_u64(
            vreinterpret_u64_u16(vshrn_n_u32(vreinterpretq_u32_u16(cmp4), 4)), 0);
        if (mask4 != 0) {
            int index = trailing_zeroes(mask4) / 8;
            return start + index + 3 * step;
        }

        start += 4 * step;
    }

    while (size_t(end - start) >= step) {
        uint16x8_t data = vld1q_u16(reinterpret_cast<const uint16_t *>(start));
        uint16x8_t cmp = vceqq_u16(data, char_vec);
        uint64_t mask = vget_lane_u64(
            vreinterpret_u64_u16(vshrn_n_u32(vreinterpretq_u32_u16(cmp), 4)), 0);

        if (mask != 0) {
            int index = trailing_zeroes(mask) / 8;
            return start + index;
        }

        start += step;
    }

    for (; start < end; ++start) {
        if (*start == character) {
            return start;
        }
    }

    return end;
}
