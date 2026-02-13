#include <riscv_vector.h>
#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_latin1_to_utf16(const char *buf, size_t len, char16_t *utf16_output) {
  const char *src = buf;
  char16_t *dst = utf16_output;
  char16_t *beg = dst;
  
  for (size_t vl; len > 0; len -= vl, src += vl, dst += vl) {
    vl = __riscv_vsetvl_e8m4(len);
    vuint8m4_t v = __riscv_vle8_v_u8m4((uint8_t *)src, vl);
    __riscv_vse16_v_u16m8((uint16_t *)dst, __riscv_vzext_vf2_u16m8(v, vl), vl);
  }
  
  return dst - beg;
}
