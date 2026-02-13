#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_latin1_to_utf32(const char *buf, size_t len, char32_t *utf32_output) {
  for (size_t i = 0; i < len; i++) {
    utf32_output[i] = char32_t(static_cast<uint8_t>(buf[i]));
  }
  return len;
}
