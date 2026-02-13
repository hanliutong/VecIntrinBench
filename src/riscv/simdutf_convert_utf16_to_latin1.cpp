#include <riscv_vector.h>
#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf16_to_latin1(const char16_t *buf, size_t len, char *latin1_output) {
  const char16_t *src = buf;
  const char16_t *beg = src;
  char *dst = latin1_output;
  
  for (size_t vl; len > 0; len -= vl, src += vl, dst += vl) {
    vl = __riscv_vsetvl_e16m8(len);
    vuint16m8_t v = __riscv_vle16_v_u16m8((uint16_t *)src, vl);
    long idx = __riscv_vfirst_m_b2(__riscv_vmsgtu_vx_u16m8_b2(v, 255, vl), vl);
    if (idx >= 0)
      return 0;
    __riscv_vse8_v_u8m4((uint8_t *)dst, __riscv_vncvt_x_x_w_u8m4(v, vl), vl);
  }
  
  return src - beg;
}
