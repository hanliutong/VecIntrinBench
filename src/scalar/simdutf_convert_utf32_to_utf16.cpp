#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf32_to_utf16(const char32_t *buf, size_t len, char16_t *utf16_output) {
  char16_t *start = utf16_output;
  
  for (size_t i = 0; i < len; i++) {
    uint32_t word = buf[i];
    if ((word & 0xFFFF0000) == 0) {
      if (word >= 0xD800 && word <= 0xDFFF) {
        return 0;
      }
      *utf16_output++ = char16_t(word);
    } else {
      if (word > 0x10FFFF) {
        return 0;
      }
      word -= 0x10000;
      uint16_t high_surrogate = uint16_t(0xD800 + (word >> 10));
      uint16_t low_surrogate = uint16_t(0xDC00 + (word & 0x3FF));
      *utf16_output++ = char16_t(high_surrogate);
      *utf16_output++ = char16_t(low_surrogate);
    }
  }
  
  return utf16_output - start;
}
