#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf16_to_latin1(const char16_t *buf, size_t len, char *latin1_output) {
  for (size_t i = 0; i < len; i++) {
    uint16_t word = buf[i];
    if (word <= 0xff) {
      latin1_output[i] = char(word);
    } else {
      return 0;
    }
  }
  return len;
}
