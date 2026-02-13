#include <stddef.h>
#include <stdint.h>

size_t simdutf_utf8_length_from_utf16le(const char16_t *buf, size_t len) {
  size_t counter = 0;
  for (size_t i = 0; i < len; i++) {
    char16_t word = buf[i];
    counter++;
    counter += (word > 0x7F);
    counter += ((word > 0x7FF && word <= 0xD7FF) || (word >= 0xE000));
  }
  return counter;
}
