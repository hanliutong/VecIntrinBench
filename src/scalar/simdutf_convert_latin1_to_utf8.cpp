#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_latin1_to_utf8(const char *buf, size_t len, char *utf8_output) {
  const uint8_t *data = reinterpret_cast<const uint8_t *>(buf);
  size_t pos = 0;
  size_t utf8_pos = 0;

  while (pos < len) {
    uint8_t byte = data[pos];
    if (byte < 0x80) {
      utf8_output[utf8_pos++] = char(byte);
      pos++;
    } else {
      utf8_output[utf8_pos++] = char((byte >> 6) | 0b11000000);
      utf8_output[utf8_pos++] = char((byte & 0b111111) | 0b10000000);
      pos++;
    }
  }
  
  return utf8_pos;
}
