#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf16_to_utf32(const char16_t *buf, size_t len, char32_t *utf32_output) {
  size_t pos = 0;
  char32_t *start = utf32_output;
  
  while (pos < len) {
    uint16_t word = buf[pos];
    if ((word & 0xF800) != 0xD800) {
      *utf32_output++ = char32_t(word);
      pos++;
    } else {
      if (pos + 1 >= len) return 0;
      uint16_t diff = uint16_t(word - 0xD800);
      if (diff > 0x3FF) return 0;
      uint16_t next_word = buf[pos + 1];
      uint16_t diff2 = uint16_t(next_word - 0xDC00);
      if (diff2 > 0x3FF) return 0;
      uint32_t value = (diff << 10) + diff2 + 0x10000;
      *utf32_output++ = char32_t(value);
      pos += 2;
    }
  }
  
  return utf32_output - start;
}
