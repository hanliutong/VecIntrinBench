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

static size_t convert_masked_utf8_to_utf16(const char *input,
                                           uint64_t utf8_end_of_code_point_mask,
                                           char16_t *&utf16_output) {
    uint8x16_t in = vld1q_u8(reinterpret_cast<const uint8_t *>(input));
    const uint16_t input_utf8_end_of_code_point_mask =
        utf8_end_of_code_point_mask & 0xfff;

    if ((utf8_end_of_code_point_mask & 0xFFFF) == 0xffff) {
        int8x16x2_t pair = {{vreinterpretq_s8_u8(in), vmovq_n_s8(0)}};
        vst2q_s8(reinterpret_cast<int8_t *>(utf16_output), pair);
        utf16_output += 16;
        return 16;
    }
    if (input_utf8_end_of_code_point_mask == 0x924) {
        uint16x4_t composed = convert_utf8_3_byte_to_utf16(in);
        vst1_u16(reinterpret_cast<uint16_t *>(utf16_output), composed);
        utf16_output += 4;
        return 12;
    }
    if ((utf8_end_of_code_point_mask & 0xFFF) == 0xaaa) {
        uint16x8_t composed = convert_utf8_2_byte_to_utf16(in);
        vst1q_u16(reinterpret_cast<uint16_t *>(utf16_output), composed);
        utf16_output += 6;
        return 12;
    }

    const uint8_t idx =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][0];
    const uint8_t consumed =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][1];

    if (idx < 64) {
        uint16x8_t composed = convert_utf8_1_to_2_byte_to_utf16(in, idx);
        vst1q_u16(reinterpret_cast<uint16_t *>(utf16_output), composed);
        utf16_output += 6;
        return consumed;
    } else if (idx < 145) {
        uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
            simdutf::tables::utf8_to_utf16::shufutf8[idx]));
        uint32x4_t perm = vreinterpretq_u32_u8(vqtbl1q_u8(in, sh));
        uint16x4_t lowperm = vmovn_u32(perm);
        uint16x4_t middlebyte = vbic_u16(lowperm, vmov_n_u16((uint16_t)(~0xFF00)));
        uint16x4_t ascii_val = vand_u16(lowperm, vmov_n_u16(0x7F));
        uint16x4_t highperm = vshrn_n_u32(perm, 16);
        uint16x4_t middlelow = vsra_n_u16(ascii_val, middlebyte, 2);
        uint16x4_t composed = vsli_n_u16(middlelow, highperm, 12);
        vst1_u16(reinterpret_cast<uint16_t *>(utf16_output), composed);
        utf16_output += 4;
        return consumed;
    } else if (idx < 209) {
        if (input_utf8_end_of_code_point_mask == 0x888) {
            uint8x16_t swap = vrev16q_u8(in);
            uint32x4_t shift = vreinterpretq_u32_u8(vshlq_n_u8(swap, 2));
            uint32x4_t magic = vmovq_n_u32(0xDC00E7C0);
            uint32x4_t trail =
                vbslq_u32(vmovq_n_u32(0x0000FF00), vreinterpretq_u32_u8(swap), shift);
            uint16x8_t magic_with_low_2 =
                vreinterpretq_u16_u32(vsraq_n_u32(magic, shift, 30));
            uint32x4_t lead = vreinterpretq_u32_u16(
                vsliq_n_u16(vreinterpretq_u16_u8(swap), vreinterpretq_u16_u8(in), 6));
            lead = vbicq_u32(lead, vmovq_n_u32((uint32_t)(~0x03FFFFFF)));
            uint16x8_t blend = vreinterpretq_u16_u32(
                vbslq_u32(vmovq_n_u32(0x0000FFFF), trail, lead));
            uint16x8_t composed = vaddq_u16(blend, magic_with_low_2);
            uint16_t buffer[8];
            vst1q_u16(reinterpret_cast<uint16_t *>(buffer), composed);
            for (int k = 0; k < 6; k++) {
                utf16_output[k] = buffer[k];
            }
            uint8x16_t expected_mask = {0xf8, 0xc0, 0xc0, 0xc0, 0xf8, 0xc0,
                                        0xc0, 0xc0, 0xf8, 0xc0, 0xc0, 0xc0,
                                        0x0,  0x0,  0x0,  0x0};
            uint8x16_t expected = {0xf0, 0x80, 0x80, 0x80, 0xf0, 0x80, 0x80, 0x80,
                                   0xf0, 0x80, 0x80, 0x80, 0x0,  0x0,  0x0,  0x0};
            uint8x16_t check = vceqq_u8(vandq_u8(in, expected_mask), expected);
            bool correct = (vminvq_u32(vreinterpretq_u32_u8(check)) == 0xFFFFFFFF);
            if (correct) {
                utf16_output += 6;
            }
            return 12;
        }
        uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
            simdutf::tables::utf8_to_utf16::shufutf8[idx]));
        uint32x4_t perm = vreinterpretq_u32_u8(vqtbl1q_u8(in, sh));
        uint32_t permbuffer[4];
        vst1q_u32(permbuffer, perm);
        uint32x4_t ascii_val = vandq_u32(perm, vmovq_n_u32(0x7f));
        uint32x4_t middlehigh = vshlq_n_u32(perm, 2);
        uint32x4_t middlebyte = vandq_u32(perm, vmovq_n_u32(0x3F00));
        uint32x4_t ab = vbslq_u32(vmovq_n_u32(0xFF000000), perm, middlehigh);
        uint32x4_t abc =
            vbslq_u32(vmovq_n_u32(0xFFFC0000), ab, vshlq_n_u32(middlebyte, 4));
        uint32x4_t composed = vsraq_n_u32(ascii_val, abc, 6);
        uint32x4_t mixed = vbslq_u32(vmovq_n_u32(0xFFFF0000), abc, composed);
        uint16x8_t masked_pair = vreinterpretq_u16_u32(
            vbicq_u32(mixed, vmovq_n_u32((uint32_t)(~0xFFFF03FF))));
        uint16x8_t magic = vreinterpretq_u16_u32(vmovq_n_u32(0xE7C0DC00));
        uint32x4_t surrogates =
            vreinterpretq_u32_u16(vaddq_u16(masked_pair, magic));
        uint32x4_t is_pair = vcltzq_s32(vreinterpretq_s32_u32(perm));
        uint32x4_t selected = vbslq_u32(is_pair, surrogates, composed);
        uint32_t buffer[4];
        vst1q_u32(buffer, selected);
        for (size_t i = 0; i < 3; i++) {
            if ((permbuffer[i] & 0xf8000000) == 0xf0000000) {
                utf16_output[0] = uint16_t(buffer[i] >> 16);
                utf16_output[1] = uint16_t(buffer[i] & 0xFFFF);
                utf16_output += 2;
            } else {
                utf16_output[0] = uint16_t(buffer[i] & 0xFFFF);
                utf16_output++;
            }
        }
        return consumed;
    } else {
        return 12;
    }
}

static size_t scalar_utf8_to_utf16(const char *buf, size_t len, char16_t *utf16_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char16_t *start = utf16_output;
    size_t pos = 0;
    while (pos < len) {
        uint8_t b = data[pos];
        if (b < 0x80) {
            *utf16_output++ = char16_t(b);
            pos++;
        } else if ((b & 0xE0) == 0xC0) {
            if (pos + 1 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x1F) << 6 | (data[pos + 1] & 0x3F);
            if (cp < 0x80 || cp > 0x7FF) return 0;
            *utf16_output++ = char16_t(cp);
            pos += 2;
        } else if ((b & 0xF0) == 0xE0) {
            if (pos + 2 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            if ((data[pos + 2] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x0F) << 12 | (data[pos + 1] & 0x3F) << 6 | (data[pos + 2] & 0x3F);
            if (cp < 0x800 || cp > 0xFFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return 0;
            *utf16_output++ = char16_t(cp);
            pos += 3;
        } else if ((b & 0xF8) == 0xF0) {
            if (pos + 3 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            if ((data[pos + 2] & 0xC0) != 0x80) return 0;
            if ((data[pos + 3] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x07) << 18 | (data[pos + 1] & 0x3F) << 12 |
                          (data[pos + 2] & 0x3F) << 6 | (data[pos + 3] & 0x3F);
            if (cp <= 0xFFFF || cp > 0x10FFFF) return 0;
            cp -= 0x10000;
            *utf16_output++ = char16_t(0xD800 + (cp >> 10));
            *utf16_output++ = char16_t(0xDC00 + (cp & 0x3FF));
            pos += 4;
        } else {
            return 0;
        }
    }
    return utf16_output - start;
}

size_t simdutf_convert_utf8_to_utf16(const char *buf, size_t len, char16_t *utf16_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char16_t *start = utf16_output;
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
            int8x16x2_t pair = {{vreinterpretq_s8_u8(in), vmovq_n_s8(0)}};
            vst2q_s8(reinterpret_cast<int8_t *>(utf16_output), pair);
            utf16_output += 16;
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
            size_t consumed = convert_masked_utf8_to_utf16(
                buf + pos, utf8_end_of_code_point_mask, utf16_output);
            if (consumed == 0) return 0;
            pos += consumed;
            utf8_end_of_code_point_mask >>= consumed;
            if ((utf8_end_of_code_point_mask & 0xFFF) == 0) break;
        }
    }

    if (pos < len) {
        size_t howmany = scalar_utf8_to_utf16(buf + pos, len - pos, utf16_output);
        if (howmany == 0 && pos < len) return 0;
        utf16_output += howmany;
    }

    return utf16_output - start;
}
