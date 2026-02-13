#include <stddef.h>
#include <stdint.h>
#include <arm_neon.h>

size_t simdutf_convert_utf16_to_utf32(const char16_t *buf, size_t len, char32_t *utf32_output) {
  uint32_t *utf32_out = reinterpret_cast<uint32_t *>(utf32_output);
  const char16_t *end = buf + len;
  char32_t *start = utf32_output;

  const uint16x8_t v_f800 = vmovq_n_u16((uint16_t)0xf800);
  const uint16x8_t v_d800 = vmovq_n_u16((uint16_t)0xd800);

  while (end - buf >= 8) {
    uint16x8_t in = vld1q_u16(reinterpret_cast<const uint16_t *>(buf));

    const uint16x8_t surrogates_bytemask =
        vceqq_u16(vandq_u16(in, v_f800), v_d800);
    
    if (vmaxvq_u16(surrogates_bytemask) == 0) {
      vst1q_u32(utf32_out, vmovl_u16(vget_low_u16(in)));
      vst1q_u32(utf32_out + 4, vmovl_high_u16(in));
      utf32_out += 8;
      buf += 8;
    } else {
      size_t forward = 15;
      size_t k = 0;
      if (size_t(end - buf) < forward + 1) {
        forward = size_t(end - buf - 1);
      }
      for (; k < forward; k++) {
        uint16_t word = buf[k];
        if ((word & 0xF800) != 0xD800) {
          *utf32_out++ = char32_t(word);
        } else {
          uint16_t diff = uint16_t(word - 0xD800);
          uint16_t next_word = buf[k + 1];
          k++;
          uint16_t diff2 = uint16_t(next_word - 0xDC00);
          if ((diff | diff2) > 0x3FF) {
            return 0;
          }
          uint32_t value = (diff << 10) + diff2 + 0x10000;
          *utf32_out++ = char32_t(value);
        }
      }
      buf += k;
    }
  }
  
  while (buf < end) {
    uint16_t word = *buf;
    if ((word & 0xF800) != 0xD800) {
      *utf32_out++ = char32_t(word);
      buf++;
    } else {
      if (buf + 1 >= end) return 0;
      uint16_t diff = uint16_t(word - 0xD800);
      uint16_t next_word = buf[1];
      uint16_t diff2 = uint16_t(next_word - 0xDC00);
      if ((diff | diff2) > 0x3FF) return 0;
      uint32_t value = (diff << 10) + diff2 + 0x10000;
      *utf32_out++ = char32_t(value);
      buf += 2;
    }
  }
  
  return reinterpret_cast<char32_t *>(utf32_out) - start;
}
