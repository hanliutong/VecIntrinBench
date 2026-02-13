#include <stddef.h>
#include <stdint.h>
#include <arm_neon.h>

size_t simdutf_convert_latin1_to_utf16(const char *buf, size_t len, char16_t *utf16_output) {
  const char *end = buf + len;
  char16_t *start = utf16_output;

  while (end - buf >= 16) {
    uint8x16_t in8 = vld1q_u8(reinterpret_cast<const uint8_t *>(buf));
    uint16x8_t inlow = vmovl_u8(vget_low_u8(in8));
    vst1q_u16(reinterpret_cast<uint16_t *>(utf16_output), inlow);
    uint16x8_t inhigh = vmovl_u8(vget_high_u8(in8));
    vst1q_u16(reinterpret_cast<uint16_t *>(utf16_output + 8), inhigh);
    utf16_output += 16;
    buf += 16;
  }

  while (buf < end) {
    *utf16_output++ = char16_t(static_cast<uint8_t>(*buf++));
  }

  return utf16_output - start;
}
