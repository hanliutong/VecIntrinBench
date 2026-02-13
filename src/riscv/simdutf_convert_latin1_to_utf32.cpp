#include <riscv_vector.h>
#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_latin1_to_utf32(const char *buf, size_t len, char32_t *utf32_output) {
  const char *src = buf;
  char32_t *dst = utf32_output;
  char32_t *beg = dst;
  
  for (size_t vl; len > 0; len -= vl, src += vl, dst += vl) {
    vl = __riscv_vsetvl_e8m2(len);
    vuint8m2_t v = __riscv_vle8_v_u8m2((uint8_t *)src, vl);
    __riscv_vse32_v_u32m8((uint32_t *)dst, __riscv_vzext_vf4_u32m8(v, vl), vl);
  }
  
  return dst - beg;
}
