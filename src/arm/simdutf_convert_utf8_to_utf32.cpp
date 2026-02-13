#include <arm_neon.h>
#include <stddef.h>
#include <stdint.h>
#include "simdutf_utf8_to_utf16_tables.h"

static inline uint16x4_t convert_utf8_3_byte_to_utf16(uint8x16_t in) {
    static const uint8_t sh_data[16] = {0, 2, 3, 5, 6, 8, 9, 11, 1, 1, 4, 4, 7, 7, 10, 10};
    uint8x16_t sh = vld1q_u8(sh_data);
    uint8x16_t perm = vqtbl1q_u8(in, sh);
    uint8x8_t perm_low = vget_low_u8(perm);
    uint8x8_t perm_high = vget_high_u8(perm);
    uint16x4_t mid = vreinterpret_u16_u8(perm_high);
    uint16x4_t high = vreinterpret_u16_u8(perm_low);
    uint16x4_t mid_high = vsli_n_u16(mid, high, 6);
    uint16x4_t low = vreinterpret_u16_u8(vrev16_u8(perm_low));
    return vsli_n_u16(low, mid_high, 6);
}

static inline uint16x8_t convert_utf8_2_byte_to_utf16(uint8x16_t in) {
    uint16x8_t upper = vreinterpretq_u16_u8(in);
    uint16x8_t lower = vreinterpretq_u16_u8(vrev16q_u8(in));
    uint16x8_t upper_masked = vandq_u16(upper, vmovq_n_u16(0x1F));
    return vsliq_n_u16(lower, upper_masked, 6);
}

static inline uint16x8_t convert_utf8_1_to_2_byte_to_utf16(uint8x16_t in, size_t idx) {
    uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
        simdutf::tables::utf8_to_utf16::shufutf8[idx]));
    uint16x8_t perm = vreinterpretq_u16_u8(vqtbl1q_u8(in, sh));
    uint16x8_t ascii = vandq_u16(perm, vmovq_n_u16(0x7f));
    uint16x8_t highbyte = vandq_u16(perm, vmovq_n_u16(0x1f00));
    return vsraq_n_u16(ascii, highbyte, 2);
}

static inline void store_ascii_as_utf32(uint8x16_t in, uint32_t *p) {
    static const uint8_t tb1_d[16] = {0, 255, 255, 255, 1, 255, 255, 255, 2, 255, 255, 255, 3, 255, 255, 255};
    static const uint8_t tb2_d[16] = {4, 255, 255, 255, 5, 255, 255, 255, 6, 255, 255, 255, 7, 255, 255, 255};
    static const uint8_t tb3_d[16] = {8, 255, 255, 255, 9, 255, 255, 255, 10, 255, 255, 255, 11, 255, 255, 255};
    uint8x16_t tb1 = vld1q_u8(tb1_d);
    uint8x16_t tb2 = vld1q_u8(tb2_d);
    uint8x16_t tb3 = vld1q_u8(tb3_d);
    vst1q_u8((uint8_t *)(p + 0), vqtbl1q_u8(in, tb1));
    vst1q_u8((uint8_t *)(p + 4), vqtbl1q_u8(in, tb2));
    vst1q_u8((uint8_t *)(p + 8), vqtbl1q_u8(in, tb3));
}

static size_t convert_masked_utf8_to_utf32(const char *input,
                                           uint64_t utf8_end_of_code_point_mask,
                                           char32_t *&utf32_out) {
    uint32_t *&utf32_output = reinterpret_cast<uint32_t *&>(utf32_out);
    uint8x16_t in = vld1q_u8(reinterpret_cast<const uint8_t *>(input));
    const uint16_t input_utf8_end_of_code_point_mask =
        utf8_end_of_code_point_mask & 0xFFF;

    if (utf8_end_of_code_point_mask == 0xfff) {
        store_ascii_as_utf32(in, utf32_output);
        utf32_output += 12;
        return 12;
    }
    if (input_utf8_end_of_code_point_mask == 0x924) {
        uint16x4_t composed_utf16 = convert_utf8_3_byte_to_utf16(in);
        uint16x4x2_t interleaver = {{composed_utf16, vmov_n_u16(0)}};
        vst2_u16(reinterpret_cast<uint16_t *>(utf32_output), interleaver);
        utf32_output += 4;
        return 12;
    }
    if (input_utf8_end_of_code_point_mask == 0xaaa) {
        uint16x8_t composed_utf16 = convert_utf8_2_byte_to_utf16(in);
        uint16x8x2_t interleaver = {{composed_utf16, vmovq_n_u16(0)}};
        vst2q_u16(reinterpret_cast<uint16_t *>(utf32_output), interleaver);
        utf32_output += 6;
        return 12;
    }

    const uint8_t idx =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][0];
    const uint8_t consumed =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][1];

    if (idx < 64) {
        uint16x8_t composed_utf16 = convert_utf8_1_to_2_byte_to_utf16(in, idx);
        uint16x8x2_t interleaver = {{composed_utf16, vmovq_n_u16(0)}};
        vst2q_u16(reinterpret_cast<uint16_t *>(utf32_output), interleaver);
        utf32_output += 6;
        return consumed;
    } else if (idx < 145) {
        uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
            simdutf::tables::utf8_to_utf16::shufutf8[idx]));
        uint32x4_t perm = vreinterpretq_u32_u8(vqtbl1q_u8(in, sh));
        uint32x4_t ascii = vandq_u32(perm, vmovq_n_u32(0x7F));
        uint32x4_t high = vshrq_n_u32(perm, 4);
        uint32x4_t middle = vreinterpretq_u32_u16(
            vbicq_u16(vreinterpretq_u16_u32(perm),
                      vmovq_n_u16((uint16_t)(~0xff00))));
        uint32x4_t lowmid = vsraq_n_u32(ascii, middle, 2);
        uint32x4_t composed = vbslq_u32(vmovq_n_u32(0x0000F000), high, lowmid);
        vst1q_u32(utf32_output, composed);
        utf32_output += 4;
        return consumed;
    } else if (idx < 209) {
        if (input_utf8_end_of_code_point_mask == 0x888) {
            uint16x8_t swap1 = vreinterpretq_u16_u8(vrev16q_u8(in));
            uint16x8_t merge1 = vsliq_n_u16(swap1, vreinterpretq_u16_u8(in), 6);
            uint32x4_t swap2 = vreinterpretq_u32_u16(vrev32q_u16(merge1));
            uint32x4_t merge2 = vsliq_n_u32(swap2, vreinterpretq_u32_u16(merge1), 12);
            uint32x4_t composed = vandq_u32(merge2, vmovq_n_u32(0x1FFFFF));
            vst1q_u32(utf32_output, composed);
            utf32_output += 3;
            return 12;
        }
        uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
            simdutf::tables::utf8_to_utf16::shufutf8[idx]));
        uint32x4_t perm = vreinterpretq_u32_u8(vqtbl1q_u8(in, sh));
        uint32x4_t ascii = vandq_u32(perm, vmovq_n_u32(0x7f));
        uint32x4_t middle = vandq_u32(perm, vmovq_n_u32(0x3f00));
        uint8x16_t correction =
            vreinterpretq_u8_u32(vandq_u32(perm, vmovq_n_u32(0x00400000)));
        uint32x4_t corrected = vreinterpretq_u32_u8(
            vsraq_n_u8(vreinterpretq_u8_u32(perm), correction, 1));
        uint32x4_t cd = vsraq_n_u32(ascii, middle, 2);
        uint32x4_t ab = vbslq_u32(vmovq_n_u32(0x01C0000),
                                   vshrq_n_u32(corrected, 6),
                                   vshrq_n_u32(corrected, 4));
        uint32x4_t composed = vbslq_u32(vmovq_n_u32(0xFFE00FFF), cd, ab);
        vst1q_u32(utf32_output, composed);
        utf32_output += 3;
        return consumed;
    } else {
        return 12;
    }
}

static size_t scalar_utf8_to_utf32(const char *buf, size_t len, char32_t *utf32_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char32_t *start = utf32_output;
    size_t pos = 0;
    while (pos < len) {
        uint8_t b = data[pos];
        if (b < 0x80) {
            *utf32_output++ = char32_t(b);
            pos++;
        } else if ((b & 0xE0) == 0xC0) {
            if (pos + 1 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x1F) << 6 | (data[pos + 1] & 0x3F);
            if (cp < 0x80 || cp > 0x7FF) return 0;
            *utf32_output++ = char32_t(cp);
            pos += 2;
        } else if ((b & 0xF0) == 0xE0) {
            if (pos + 2 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            if ((data[pos + 2] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x0F) << 12 | (data[pos + 1] & 0x3F) << 6 | (data[pos + 2] & 0x3F);
            if (cp < 0x800 || cp > 0xFFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return 0;
            *utf32_output++ = char32_t(cp);
            pos += 3;
        } else if ((b & 0xF8) == 0xF0) {
            if (pos + 3 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            if ((data[pos + 2] & 0xC0) != 0x80) return 0;
            if ((data[pos + 3] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x07) << 18 | (data[pos + 1] & 0x3F) << 12 |
                          (data[pos + 2] & 0x3F) << 6 | (data[pos + 3] & 0x3F);
            if (cp <= 0xFFFF || cp > 0x10FFFF) return 0;
            *utf32_output++ = char32_t(cp);
            pos += 4;
        } else {
            return 0;
        }
    }
    return utf32_output - start;
}

size_t simdutf_convert_utf8_to_utf32(const char *buf, size_t len, char32_t *utf32_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char32_t *start = utf32_output;
    size_t pos = 0;

    size_t leading_byte = 0;
    size_t margin = len;
    for (; margin > 0 && leading_byte < 8; margin--) {
        leading_byte += (int8_t(buf[margin - 1]) > -65);
    }
    const size_t safety_margin = len - margin + 1;

    while (pos + 16 + safety_margin <= len) {
        uint8x16_t in = vld1q_u8(data + pos);

        if (vmaxvq_u8(in) < 0x80) {
            uint16x8_t w0 = vmovl_u8(vget_low_u8(in));
            uint16x8_t w1 = vmovl_u8(vget_high_u8(in));
            vst1q_u32((uint32_t *)utf32_output + 0, vmovl_u16(vget_low_u16(w0)));
            vst1q_u32((uint32_t *)utf32_output + 4, vmovl_u16(vget_high_u16(w0)));
            vst1q_u32((uint32_t *)utf32_output + 8, vmovl_u16(vget_low_u16(w1)));
            vst1q_u32((uint32_t *)utf32_output + 12, vmovl_u16(vget_high_u16(w1)));
            utf32_output += 16;
            pos += 16;
            continue;
        }

        uint8x16_t is_not_cont =
            vcgeq_s8(vreinterpretq_s8_u8(in), vmovq_n_s8(-64));

        static const uint8_t bit_weights_data[16] = {
            0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80,
            0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};
        uint8x16_t bit_weights = vld1q_u8(bit_weights_data);
        uint8x16_t weighted = vandq_u8(is_not_cont, bit_weights);
        uint8_t lo_sum = vaddv_u8(vget_low_u8(weighted));
        uint8_t hi_sum = vaddv_u8(vget_high_u8(weighted));
        uint16_t leading_mask = ((uint16_t)hi_sum << 8) | lo_sum;

        if ((leading_mask & 0x1) == 0) {
            return 0;
        }

        uint64_t utf8_end_of_code_point_mask = (uint64_t)(leading_mask >> 1);

        size_t max_starting_point = pos + 12;
        while (pos < max_starting_point) {
            size_t consumed = convert_masked_utf8_to_utf32(
                buf + pos, utf8_end_of_code_point_mask, utf32_output);
            if (consumed == 0) return 0;
            pos += consumed;
            utf8_end_of_code_point_mask >>= consumed;
            if ((utf8_end_of_code_point_mask & 0xFFF) == 0) break;
        }
    }

    if (pos < len) {
        size_t howmany = scalar_utf8_to_utf32(buf + pos, len - pos, utf32_output);
        if (howmany == 0 && pos < len) return 0;
        utf32_output += howmany;
    }

    return utf32_output - start;
}
