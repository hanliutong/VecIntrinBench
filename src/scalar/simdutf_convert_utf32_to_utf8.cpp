#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf32_to_utf8(const char32_t *buf, size_t len, char *utf8_output) {
  const char32_t *src = buf;
  char *dst = utf8_output;
  
  for (size_t i = 0; i < len; i++) {
    uint32_t word = src[i];
    if ((word & 0xFFFFFF80) == 0) {
      *dst++ = char(word);
    } else if ((word & 0xFFFFF800) == 0) {
      *dst++ = char((word >> 6) | 0b11000000);
      *dst++ = char((word & 0b111111) | 0b10000000);
    } else if ((word & 0xFFFF0000) == 0) {
      if (word >= 0xD800 && word <= 0xDFFF) {
        return 0;
      }
      *dst++ = char((word >> 12) | 0b11100000);
      *dst++ = char(((word >> 6) & 0b111111) | 0b10000000);
      *dst++ = char((word & 0b111111) | 0b10000000);
    } else {
      if (word > 0x10FFFF) {
        return 0;
      }
      *dst++ = char((word >> 18) | 0b11110000);
      *dst++ = char(((word >> 12) & 0b111111) | 0b10000000);
      *dst++ = char(((word >> 6) & 0b111111) | 0b10000000);
      *dst++ = char((word & 0b111111) | 0b10000000);
    }
  }
  
  return dst - utf8_output;
}
