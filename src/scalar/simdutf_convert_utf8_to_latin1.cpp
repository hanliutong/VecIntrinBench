#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf8_to_latin1(const char *buf, size_t len, char *latin1_output) {
  const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
  char *start = latin1_output;
  size_t pos = 0;

  while (pos < len) {
    uint8_t leading_byte = data[pos];
    if (leading_byte < 0b10000000) {
      *latin1_output++ = char(leading_byte);
      pos++;
    } else if ((leading_byte & 0b11100000) == 0b11000000) {
      if (pos + 1 >= len) return 0;
      if ((data[pos + 1] & 0b11000000) != 0b10000000) return 0;
      uint32_t code_point =
          (leading_byte & 0b00011111) << 6 | (data[pos + 1] & 0b00111111);
      if (code_point < 0x80 || code_point > 0xFF) return 0;
      *latin1_output++ = char(code_point);
      pos += 2;
    } else {
      return 0;
    }
  }
  
  return latin1_output - start;
}
