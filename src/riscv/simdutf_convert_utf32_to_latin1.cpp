#include <riscv_vector.h>
#include <stddef.h>
#include <stdint.h>

size_t simdutf_convert_utf32_to_latin1(const char32_t *buf, size_t len, char *latin1_output) {
  const char32_t *src = buf;
  const char32_t *beg = src;
  char *dst = latin1_output;
  
  for (size_t vl; len > 0; len -= vl, src += vl, dst += vl) {
    vl = __riscv_vsetvl_e32m8(len);
    vuint32m8_t v = __riscv_vle32_v_u32m8((uint32_t *)src, vl);
    long idx = __riscv_vfirst_m_b4(__riscv_vmsgtu_vx_u32m8_b4(v, 255, vl), vl);
    if (idx >= 0)
      return 0;
    __riscv_vse8_v_u8m2(
        (uint8_t *)dst,
        __riscv_vncvt_x_x_w_u8m2(__riscv_vncvt_x_x_w_u16m4(v, vl), vl), vl);
  }
  
  return src - beg;
}
