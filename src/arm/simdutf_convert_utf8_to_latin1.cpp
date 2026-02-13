#include <arm_neon.h>
#include <stddef.h>
#include <stdint.h>
#include "simdutf_utf8_to_utf16_tables.h"

static size_t convert_masked_utf8_to_latin1(const char *input,
                                            uint64_t utf8_end_of_code_point_mask,
                                            char *&latin1_output) {
    uint8x16_t in = vld1q_u8(reinterpret_cast<const uint8_t *>(input));
    const uint16_t input_utf8_end_of_code_point_mask =
        utf8_end_of_code_point_mask & 0xfff;

    if (utf8_end_of_code_point_mask == 0xfff) {
        vst1q_u8(reinterpret_cast<uint8_t *>(latin1_output), in);
        latin1_output += 12;
        return 12;
    }

    const uint8_t idx =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][0];
    const uint8_t consumed =
        simdutf::tables::utf8_to_utf16::utf8bigindex[input_utf8_end_of_code_point_mask][1];

    if (idx >= 64) {
        return consumed;
    }

    uint8x16_t sh = vld1q_u8(reinterpret_cast<const uint8_t *>(
        simdutf::tables::utf8_to_utf16::shufutf8[idx]));
    uint16x8_t perm = vreinterpretq_u16_u8(vqtbl1q_u8(in, sh));
    uint16x8_t ascii = vandq_u16(perm, vmovq_n_u16(0x7f));
    uint16x8_t highbyte = vandq_u16(perm, vmovq_n_u16(0x1f00));
    uint16x8_t composed = vsraq_n_u16(ascii, highbyte, 2);
    uint8x8_t latin1_packed = vmovn_u16(composed);
    vst1_u8(reinterpret_cast<uint8_t *>(latin1_output), latin1_packed);
    latin1_output += 6;
    return consumed;
}

static size_t scalar_utf8_to_latin1(const char *buf, size_t len, char *latin1_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char *start = latin1_output;
    size_t pos = 0;
    while (pos < len) {
        uint8_t b = data[pos];
        if (b < 0x80) {
            *latin1_output++ = char(b);
            pos++;
        } else if ((b & 0xE0) == 0xC0) {
            if (pos + 1 >= len) return 0;
            if ((data[pos + 1] & 0xC0) != 0x80) return 0;
            uint32_t cp = (b & 0x1F) << 6 | (data[pos + 1] & 0x3F);
            if (cp < 0x80 || cp > 0xFF) return 0;
            *latin1_output++ = char(cp);
            pos += 2;
        } else {
            return 0;
        }
    }
    return latin1_output - start;
}

size_t simdutf_convert_utf8_to_latin1(const char *buf, size_t len, char *latin1_output) {
    const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
    char *start = latin1_output;
    size_t pos = 0;

    size_t leading_byte = 0;
    size_t margin = len;
    for (; margin > 0 && leading_byte < 16; margin--) {
        leading_byte += (int8_t(buf[margin - 1]) > -65);
    }
    const size_t safety_margin = len - margin + 1;

    while (pos + 16 + safety_margin <= len) {
        uint8x16_t in = vld1q_u8(data + pos);

        if (vmaxvq_u8(in) < 0x80) {
            vst1q_u8(reinterpret_cast<uint8_t *>(latin1_output), in);
            latin1_output += 16;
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
            size_t consumed = convert_masked_utf8_to_latin1(
                buf + pos, utf8_end_of_code_point_mask, latin1_output);
            if (consumed == 0) return 0;
            pos += consumed;
            utf8_end_of_code_point_mask >>= consumed;
            if ((utf8_end_of_code_point_mask & 0xFFF) == 0) break;
        }
    }

    if (pos < len) {
        size_t howmany = scalar_utf8_to_latin1(buf + pos, len - pos, latin1_output);
        if (howmany == 0 && pos < len) return 0;
        latin1_output += howmany;
    }

    return latin1_output - start;
}
