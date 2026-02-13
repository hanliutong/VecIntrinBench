#include <stddef.h>
#include <stdint.h>
#include <cstddef>
#include <arm_neon.h>
#include "simdutf_utf32_to_utf16_tables.h"

size_t simdutf_convert_utf32_to_utf16(const char32_t *buf, size_t len, char16_t *utf16_output) {
  uint16_t *utf16_out = reinterpret_cast<uint16_t *>(utf16_output);
  const char32_t *end = buf + len;
  char16_t *start = utf16_output;

  const size_t safety_margin = 4;
  while (end - buf >= std::ptrdiff_t(8 + safety_margin)) {
    uint32x4x2_t in;
    in.val[0] = vld1q_u32(reinterpret_cast<const uint32_t *>(buf));
    in.val[1] = vld1q_u32(reinterpret_cast<const uint32_t *>(buf + 4));

    uint32_t max_val = vmaxvq_u32(vmaxq_u32(in.val[0], in.val[1]));
    if (max_val <= 0xFFFF) {
      uint16x8_t utf16_packed = vuzp1q_u16(vreinterpretq_u16_u32(in.val[0]),
                                           vreinterpretq_u16_u32(in.val[1]));

      const uint16x8_t v_d800 = vmovq_n_u16((uint16_t)0xd800);
      const uint16x8_t v_f800 = vmovq_n_u16((uint16_t)0xf800);
      const uint16x8_t forbidden_bytemask =
          vceqq_u16(vandq_u16(utf16_packed, v_f800), v_d800);
      if (vmaxvq_u32(vreinterpretq_u32_u16(forbidden_bytemask)) != 0) {
        return 0;
      }

      vst1q_u16(utf16_out, utf16_packed);
      utf16_out += 8;
      buf += 8;
    } else {
      if (max_val > 0x10ffff) {
        return 0;
      }
      
      for (int i = 0; i < 8; i++) {
        uint32_t word = buf[i];
        if ((word & 0xFFFF0000) == 0) {
          if (word >= 0xD800 && word <= 0xDFFF) {
            return 0;
          }
          *utf16_out++ = char16_t(word);
        } else {
          if (word > 0x10FFFF) {
            return 0;
          }
          word -= 0x10000;
          uint16_t high_surrogate = uint16_t(0xD800 + (word >> 10));
          uint16_t low_surrogate = uint16_t(0xDC00 + (word & 0x3FF));
          *utf16_out++ = char16_t(high_surrogate);
          *utf16_out++ = char16_t(low_surrogate);
        }
      }
      buf += 8;
    }
  }

  while (buf < end) {
    uint32_t word = *buf++;
    if ((word & 0xFFFF0000) == 0) {
      if (word >= 0xD800 && word <= 0xDFFF) {
        return 0;
      }
      *utf16_out++ = char16_t(word);
    } else {
      if (word > 0x10FFFF) {
        return 0;
      }
      word -= 0x10000;
      uint16_t high_surrogate = uint16_t(0xD800 + (word >> 10));
      uint16_t low_surrogate = uint16_t(0xDC00 + (word & 0x3FF));
      *utf16_out++ = char16_t(high_surrogate);
      *utf16_out++ = char16_t(low_surrogate);
    }
  }

  return reinterpret_cast<char16_t *>(utf16_out) - start;
}
