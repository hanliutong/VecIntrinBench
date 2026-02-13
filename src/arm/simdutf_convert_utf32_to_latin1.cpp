#include <stddef.h>
#include <stdint.h>
#include <arm_neon.h>

size_t simdutf_convert_utf32_to_latin1(const char32_t *buf, size_t len, char *latin1_output) {
  const char32_t *end = buf + len;
  char *start = latin1_output;
  
  while (end - buf >= 8) {
    uint32x4_t in1 = vld1q_u32(reinterpret_cast<const uint32_t *>(buf));
    uint32x4_t in2 = vld1q_u32(reinterpret_cast<const uint32_t *>(buf + 4));

    uint16x8_t utf16_packed = vcombine_u16(vqmovn_u32(in1), vqmovn_u32(in2));
    if (vmaxvq_u16(utf16_packed) <= 0xff) {
      uint8x8_t latin1_packed = vmovn_u16(utf16_packed);
      vst1_u8(reinterpret_cast<uint8_t *>(latin1_output), latin1_packed);
      buf += 8;
      latin1_output += 8;
    } else {
      return 0;
    }
  }
  
  while (buf < end) {
    uint32_t word = *buf++;
    if (word <= 0xff) {
      *latin1_output++ = char(word);
    } else {
      return 0;
    }
  }
  
  return latin1_output - start;
}
