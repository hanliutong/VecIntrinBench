#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf32_to_latin1(const char32_t *buf, size_t len, char *latin1_output) {
  for (size_t i = 0; i < len; i++) {
    uint32_t word = buf[i];
    if (word <= 0xff) {
      latin1_output[i] = char(word);
    } else {
      return 0;
    }
  }
  return len;
}
