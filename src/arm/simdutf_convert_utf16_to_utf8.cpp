#include <stddef.h>
#include <stdint.h>
#include <cstddef>
#include <arm_neon.h>
#include "simdutf_utf16_to_utf8_tables.h"

size_t simdutf_convert_utf16_to_utf8(const char16_t *buf, size_t len, char *utf8_output) {
  uint8_t *utf8_out = reinterpret_cast<uint8_t *>(utf8_output);
  const char16_t *end = buf + len;

  const uint16x8_t v_f800 = vmovq_n_u16((uint16_t)0xf800);
  const uint16x8_t v_d800 = vmovq_n_u16((uint16_t)0xd800);
  const uint16x8_t v_c080 = vmovq_n_u16((uint16_t)0xc080);
  const size_t safety_margin = 12;
  
  while (end - buf >= std::ptrdiff_t(16 + safety_margin)) {
    uint16x8_t in = vld1q_u16(reinterpret_cast<const uint16_t *>(buf));
    
    if (vmaxvq_u16(in) <= 0x7F) {
      uint16x8_t nextin =
          vld1q_u16(reinterpret_cast<const uint16_t *>(buf) + 8);
      if (vmaxvq_u16(nextin) > 0x7F) {
        uint8x8_t utf8_packed = vmovn_u16(in);
        vst1_u8(utf8_out, utf8_packed);
        buf += 8;
        utf8_out += 8;
        in = nextin;
      } else {
        uint8x16_t utf8_packed = vmovn_high_u16(vmovn_u16(in), nextin);
        vst1q_u8(utf8_out, utf8_packed);
        buf += 16;
        utf8_out += 16;
        continue;
      }
    }

    if (vmaxvq_u16(in) <= 0x7FF) {
      const uint16x8_t v_1f00 = vmovq_n_u16((int16_t)0x1f00);
      const uint16x8_t v_003f = vmovq_n_u16((int16_t)0x003f);

      const uint16x8_t t0 = vshlq_n_u16(in, 2);
      const uint16x8_t t1 = vandq_u16(t0, v_1f00);
      const uint16x8_t t2 = vandq_u16(in, v_003f);
      const uint16x8_t t3 = vorrq_u16(t1, t2);
      const uint16x8_t t4 = vorrq_u16(t3, v_c080);
      
      const uint16x8_t v_007f = vmovq_n_u16((uint16_t)0x007F);
      const uint16x8_t one_byte_bytemask = vcleq_u16(in, v_007f);
      const uint8x16_t utf8_unpacked =
          vreinterpretq_u8_u16(vbslq_u16(one_byte_bytemask, in, t4));
      
      const uint16x8_t mask = {0x0001, 0x0004, 0x0010, 0x0040,
                               0x0002, 0x0008, 0x0020, 0x0080};
      uint16_t m2 = vaddvq_u16(vandq_u16(one_byte_bytemask, mask));
      
      const uint8_t *row =
          &simdutf::tables::utf16_to_utf8::pack_1_2_utf8_bytes[m2][0];
      const uint8x16_t shuffle = vld1q_u8(row + 1);
      const uint8x16_t utf8_packed = vqtbl1q_u8(utf8_unpacked, shuffle);

      vst1q_u8(utf8_out, utf8_packed);
      buf += 8;
      utf8_out += row[0];
      continue;
    }
    
    const uint16x8_t surrogates_bytemask =
        vceqq_u16(vandq_u16(in, v_f800), v_d800);
    
    if (vmaxvq_u16(surrogates_bytemask) == 0) {
      const uint16x8_t dup_even = {0x0000, 0x0202, 0x0404, 0x0606,
                                   0x0808, 0x0a0a, 0x0c0c, 0x0e0e};
#define simdutf_vec(x) vmovq_n_u16(static_cast<uint16_t>(x))
      const uint16x8_t t0 = vreinterpretq_u16_u8(
          vqtbl1q_u8(vreinterpretq_u8_u16(in), vreinterpretq_u8_u16(dup_even)));
      const uint16x8_t t1 = vandq_u16(t0, simdutf_vec(0b0011111101111111));
      const uint16x8_t t2 = vorrq_u16(t1, simdutf_vec(0b1000000000000000));

      const uint16x8_t s0 = vshrq_n_u16(in, 12);
      const uint16x8_t s1 = vandq_u16(in, simdutf_vec(0b0000111111000000));
      const uint16x8_t s1s = vshlq_n_u16(s1, 2);
      const uint16x8_t s2 = vorrq_u16(s0, s1s);
      const uint16x8_t s3 = vorrq_u16(s2, simdutf_vec(0b1100000011100000));
      const uint16x8_t v_07ff = vmovq_n_u16((uint16_t)0x07FF);
      const uint16x8_t one_or_two_bytes_bytemask = vcleq_u16(in, v_07ff);
      const uint16x8_t m0 =
          vbicq_u16(simdutf_vec(0b0100000000000000), one_or_two_bytes_bytemask);
      const uint16x8_t s4 = veorq_u16(s3, m0);
#undef simdutf_vec

      const uint8x16_t out0 = vreinterpretq_u8_u16(vzip1q_u16(t2, s4));
      const uint8x16_t out1 = vreinterpretq_u8_u16(vzip2q_u16(t2, s4));

      const uint16x8_t v_007f = vmovq_n_u16((uint16_t)0x007F);
      const uint16x8_t one_byte_bytemask = vcleq_u16(in, v_007f);
      const uint16x8_t onemask = {0x0001, 0x0004, 0x0010, 0x0040,
                                  0x0100, 0x0400, 0x1000, 0x4000};
      const uint16x8_t twomask = {0x0002, 0x0008, 0x0020, 0x0080,
                                  0x0200, 0x0800, 0x2000, 0x8000};
      const uint16x8_t combined =
          vorrq_u16(vandq_u16(one_byte_bytemask, onemask),
                    vandq_u16(one_or_two_bytes_bytemask, twomask));
      const uint16_t mask = vaddvq_u16(combined);
      
      const uint8_t mask0 = uint8_t(mask);
      const uint8_t *row0 =
          &simdutf::tables::utf16_to_utf8::pack_1_2_3_utf8_bytes[mask0][0];
      const uint8x16_t shuffle0 = vld1q_u8(row0 + 1);
      const uint8x16_t utf8_0 = vqtbl1q_u8(out0, shuffle0);

      const uint8_t mask1 = static_cast<uint8_t>(mask >> 8);
      const uint8_t *row1 =
          &simdutf::tables::utf16_to_utf8::pack_1_2_3_utf8_bytes[mask1][0];
      const uint8x16_t shuffle1 = vld1q_u8(row1 + 1);
      const uint8x16_t utf8_1 = vqtbl1q_u8(out1, shuffle1);

      vst1q_u8(utf8_out, utf8_0);
      utf8_out += row0[0];
      vst1q_u8(utf8_out, utf8_1);
      utf8_out += row1[0];
      buf += 8;
    } else {
      size_t forward = 15;
      size_t k = 0;
      if (size_t(end - buf) < forward + 1) {
        forward = size_t(end - buf - 1);
      }
      for (; k < forward; k++) {
        uint16_t word = buf[k];
        if ((word & 0xFF80) == 0) {
          *utf8_out++ = char(word);
        } else if ((word & 0xF800) == 0) {
          *utf8_out++ = char((word >> 6) | 0b11000000);
          *utf8_out++ = char((word & 0b111111) | 0b10000000);
        } else if ((word & 0xF800) != 0xD800) {
          *utf8_out++ = char((word >> 12) | 0b11100000);
          *utf8_out++ = char(((word >> 6) & 0b111111) | 0b10000000);
          *utf8_out++ = char((word & 0b111111) | 0b10000000);
        } else {
          uint16_t diff = uint16_t(word - 0xD800);
          uint16_t next_word = buf[k + 1];
          k++;
          uint16_t diff2 = uint16_t(next_word - 0xDC00);
          if ((diff | diff2) > 0x3FF) {
            return 0;
          }
          uint32_t value = (diff << 10) + diff2 + 0x10000;
          *utf8_out++ = char((value >> 18) | 0b11110000);
          *utf8_out++ = char(((value >> 12) & 0b111111) | 0b10000000);
          *utf8_out++ = char(((value >> 6) & 0b111111) | 0b10000000);
          *utf8_out++ = char((value & 0b111111) | 0b10000000);
        }
      }
      buf += k;
    }
  }

  while (buf < end) {
    uint16_t word = *buf;
    if ((word & 0xFF80) == 0) {
      *utf8_out++ = char(word);
      buf++;
    } else if ((word & 0xF800) == 0) {
      *utf8_out++ = char((word >> 6) | 0b11000000);
      *utf8_out++ = char((word & 0b111111) | 0b10000000);
      buf++;
    } else if ((word & 0xF800) != 0xD800) {
      *utf8_out++ = char((word >> 12) | 0b11100000);
      *utf8_out++ = char(((word >> 6) & 0b111111) | 0b10000000);
      *utf8_out++ = char((word & 0b111111) | 0b10000000);
      buf++;
    } else {
      if (buf + 1 >= end) return 0;
      uint16_t diff = uint16_t(word - 0xD800);
      uint16_t next_word = buf[1];
      uint16_t diff2 = uint16_t(next_word - 0xDC00);
      if ((diff | diff2) > 0x3FF) return 0;
      uint32_t value = (diff << 10) + diff2 + 0x10000;
      *utf8_out++ = char((value >> 18) | 0b11110000);
      *utf8_out++ = char(((value >> 12) & 0b111111) | 0b10000000);
      *utf8_out++ = char(((value >> 6) & 0b111111) | 0b10000000);
      *utf8_out++ = char((value & 0b111111) | 0b10000000);
      buf += 2;
    }
  }

  return utf8_out - reinterpret_cast<uint8_t *>(utf8_output);
}
