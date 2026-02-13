#include <stddef.h>
#include <stdint.h>
#include <arm_neon.h>

size_t simdutf_convert_utf16_to_latin1(const char16_t *buf, size_t len, char *latin1_output) {
  const char16_t *end = buf + len;
  char *start = latin1_output;
  
  while (end - buf >= 8) {
    uint16x8_t in = vld1q_u16(reinterpret_cast<const uint16_t *>(buf));
    if (vmaxvq_u16(in) <= 0xff) {
      uint8x8_t latin1_packed = vmovn_u16(in);
      vst1_u8(reinterpret_cast<uint8_t *>(latin1_output), latin1_packed);
      buf += 8;
      latin1_output += 8;
    } else {
      return 0;
    }
  }
  
  while (buf < end) {
    uint16_t word = *buf++;
    if (word <= 0xff) {
      *latin1_output++ = char(word);
    } else {
      return 0;
    }
  }
  
  return latin1_output - start;
}
