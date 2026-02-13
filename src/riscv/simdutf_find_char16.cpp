#include <cstddef>
#include <cstdint>
#include <riscv_vector.h>

const char16_t *simdutf_find_char16(const char16_t *start, const char16_t *end, char16_t character) {
    const char16_t *src = start;
    for (size_t len = end - start, vl; len > 0; len -= vl, src += vl) {
        vl = __riscv_vsetvl_e16m8(len);
        vuint16m8_t v = __riscv_vle16_v_u16m8((uint16_t *)src, vl);
        long idx = __riscv_vfirst_m_b2(__riscv_vmseq_vx_u16m8_b2(v, character, vl), vl);
        if (idx >= 0)
            return src + idx;
    }
    return end;
}
