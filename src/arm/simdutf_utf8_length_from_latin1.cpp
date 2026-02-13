#include <cstddef>
#include <cstdint>
#include <arm_neon.h>

size_t simdutf_utf8_length_from_latin1(const char *input, size_t length) {
  const uint8_t *data = reinterpret_cast<const uint8_t *>(input);
  uint64_t result = 0;
  const int lanes = sizeof(uint8x16_t);
  uint8_t rem = length % lanes;
  const uint8_t *simd_end = data + (length / lanes) * lanes;
  const uint8x16_t threshold = vdupq_n_u8(0x80);
  for (; data < simd_end; data += lanes) {
    uint8x16_t input_vec = vld1q_u8(data);
    uint8x16_t withhighbit = vcgeq_u8(input_vec, threshold);
    result -= vaddvq_s8(vreinterpretq_s8_u8(withhighbit));
  }
  
  size_t scalar_count = 0;
  for (size_t i = 0; i < rem; i++) {
    if (simd_end[i] >> 7) {
      scalar_count++;
    }
  }
  
  return result + (length / lanes) * lanes + scalar_count + rem;
}
