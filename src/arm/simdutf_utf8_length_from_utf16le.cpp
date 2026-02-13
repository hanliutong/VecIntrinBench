#include <arm_neon.h>
#include <stddef.h>
#include <stdint.h>

static size_t utf8_length_from_utf16(const char16_t *p, size_t len) {
  size_t counter{0};
  for (size_t i = 0; i < len; i++) {
    char16_t word = p[i];
    counter++; // ASCII
    counter += static_cast<size_t>(
        word >
        0x7F);
    counter += static_cast<size_t>((word > 0x7FF && word <= 0xD7FF) ||
                                    (word >= 0xE000));
  }
  return counter;
}

static bool is_high_surrogate(char16_t c) {
  return (0xd800 <= c && c <= 0xdbff);
}

static bool is_low_surrogate(char16_t c) {
  return (0xdc00 <= c && c <= 0xdfff);
}

size_t simdutf_utf8_length_from_utf16le(const char16_t *in, size_t size) {
  constexpr size_t N = 16;

  if (N + 1 > size) {
    return utf8_length_from_utf16(in, size);
  }
  size_t count = 0;
  const auto one = vmovq_n_u8(1);

  size_t pos = 0;
  for (; size - pos >= N; pos += N) {
    auto base_input = vld2q_u8(reinterpret_cast<const uint8_t *>(in + pos));
    size_t idx = 1; 
    size_t idx_lsb = idx ^ 1;
    auto c0 =
        vminq_u8(vorrq_u8(vandq_u8(base_input.val[idx_lsb], vdupq_n_u8(0x80)),
                          base_input.val[idx]),
                 one);
    auto c1 = vminq_u8(vandq_u8(base_input.val[idx], vdupq_n_u8(0xf8)), one);
    auto is_surrogate = vcleq_u8(
        vsubq_u8(base_input.val[idx], vdupq_n_u8(0xd8)), vdupq_n_u8(7));

    auto v_count = vaddq_u8(c1, c0);
    v_count = vaddq_u8(v_count, is_surrogate);
    count += vaddlvq_u8(v_count);
  }
  count += pos;
  if (is_high_surrogate(in[pos - 1])) {
    if (pos == size) {
      count += 2;
    } else if (is_low_surrogate(in[pos])) {
      pos += 1;
      count += 2;
    }
  }
  return count + utf8_length_from_utf16(in + pos, size - pos);
}
