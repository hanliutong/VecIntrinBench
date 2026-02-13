#include <stddef.h>
#include <stdint.h>
#include <arm_neon.h>
#include "simdutf_utf16_to_utf8_tables.h"

size_t simdutf_convert_latin1_to_utf8(const char *buf, size_t len, char *utf8_output) {
  uint8_t *utf8_out = reinterpret_cast<uint8_t *>(utf8_output);
  const char *latin1_input = buf;
  const char *end = latin1_input + len;
  const uint16x8_t v_c080 = vmovq_n_u16((uint16_t)0xc080);
  
  while (end - latin1_input >= 16 + 8) {
    uint8x16_t in8 = vld1q_u8(reinterpret_cast<const uint8_t *>(latin1_input));
    if (vmaxvq_u8(in8) <= 0x7F) {
      vst1q_u8(utf8_out, in8);
      utf8_out += 16;
      latin1_input += 16;
      continue;
    }

    uint16x8_t in16 = vmovl_u8(vget_low_u8(in8));
    const uint16x8_t v_1f00 = vmovq_n_u16((int16_t)0x1f00);
    const uint16x8_t v_003f = vmovq_n_u16((int16_t)0x003f);

    const uint16x8_t t0 = vshlq_n_u16(in16, 2);
    const uint16x8_t t1 = vandq_u16(t0, v_1f00);
    const uint16x8_t t2 = vandq_u16(in16, v_003f);
    const uint16x8_t t3 = vorrq_u16(t1, t2);
    const uint16x8_t t4 = vorrq_u16(t3, v_c080);
    
    const uint16x8_t v_007f = vmovq_n_u16((uint16_t)0x007F);
    const uint16x8_t one_byte_bytemask = vcleq_u16(in16, v_007f);
    const uint8x16_t utf8_unpacked =
        vreinterpretq_u8_u16(vbslq_u16(one_byte_bytemask, in16, t4));
    
    const uint16x8_t mask = {0x0001, 0x0004, 0x0010, 0x0040,
                             0x0002, 0x0008, 0x0020, 0x0080};
    uint16_t m2 = vaddvq_u16(vandq_u16(one_byte_bytemask, mask));
    
    const uint8_t *row =
        &simdutf::tables::utf16_to_utf8::pack_1_2_utf8_bytes[m2][0];
    const uint8x16_t shuffle = vld1q_u8(row + 1);
    const uint8x16_t utf8_packed = vqtbl1q_u8(utf8_unpacked, shuffle);

    vst1q_u8(utf8_out, utf8_packed);
    latin1_input += 8;
    utf8_out += row[0];
  }

  while (latin1_input < end) {
    uint8_t byte = *reinterpret_cast<const uint8_t *>(latin1_input);
    if (byte < 0x80) {
      *utf8_out++ = byte;
    } else {
      *utf8_out++ = (byte >> 6) | 0b11000000;
      *utf8_out++ = (byte & 0b111111) | 0b10000000;
    }
    latin1_input++;
  }
  
  return utf8_out - reinterpret_cast<uint8_t *>(utf8_output);
}
