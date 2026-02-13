#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf8_to_utf32(const char *buf, size_t len, char32_t *utf32_output) {
  const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
  char32_t *start = utf32_output;
  size_t pos = 0;

  while (pos < len) {
    uint8_t leading_byte = data[pos];
    if (leading_byte < 0b10000000) {
      *utf32_output++ = char32_t(leading_byte);
      pos++;
    } else if ((leading_byte & 0b11100000) == 0b11000000) {
      if (pos + 1 >= len) return 0;
      if ((data[pos + 1] & 0b11000000) != 0b10000000) return 0;
      uint32_t code_point =
          (leading_byte & 0b00011111) << 6 | (data[pos + 1] & 0b00111111);
      if (code_point < 0x80 || 0x7ff < code_point) return 0;
      *utf32_output++ = char32_t(code_point);
      pos += 2;
    } else if ((leading_byte & 0b11110000) == 0b11100000) {
      if (pos + 2 >= len) return 0;
      if ((data[pos + 1] & 0b11000000) != 0b10000000) return 0;
      if ((data[pos + 2] & 0b11000000) != 0b10000000) return 0;
      uint32_t code_point = (leading_byte & 0b00001111) << 12 |
                            (data[pos + 1] & 0b00111111) << 6 |
                            (data[pos + 2] & 0b00111111);
      if (code_point < 0x800 || 0xffff < code_point ||
          (0xd7ff < code_point && code_point < 0xe000)) return 0;
      *utf32_output++ = char32_t(code_point);
      pos += 3;
    } else if ((leading_byte & 0b11111000) == 0b11110000) {
      if (pos + 3 >= len) return 0;
      if ((data[pos + 1] & 0b11000000) != 0b10000000) return 0;
      if ((data[pos + 2] & 0b11000000) != 0b10000000) return 0;
      if ((data[pos + 3] & 0b11000000) != 0b10000000) return 0;
      uint32_t code_point = (leading_byte & 0b00000111) << 18 |
                            (data[pos + 1] & 0b00111111) << 12 |
                            (data[pos + 2] & 0b00111111) << 6 |
                            (data[pos + 3] & 0b00111111);
      if (code_point <= 0xffff || 0x10ffff < code_point) return 0;
      *utf32_output++ = char32_t(code_point);
      pos += 4;
    } else {
      return 0;
    }
  }
  
  return utf32_output - start;
}
