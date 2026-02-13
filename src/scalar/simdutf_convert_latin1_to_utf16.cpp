#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_latin1_to_utf16(const char *buf, size_t len, char16_t *utf16_output) {
  for (size_t i = 0; i < len; i++) {
    utf16_output[i] = char16_t(static_cast<uint8_t>(buf[i]));
  }
  return len;
}
