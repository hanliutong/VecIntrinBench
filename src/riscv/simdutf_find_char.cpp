#include <cstddef>
#include <cstdint>
#include <riscv_vector.h>

const char *simdutf_find_char(const char *start, const char *end, char character) {
    const char *src = start;
    for (size_t len = end - start, vl; len > 0; len -= vl, src += vl) {
        vl = __riscv_vsetvl_e8m8(len);
        vuint8m8_t v = __riscv_vle8_v_u8m8((uint8_t *)src, vl);
        long idx = __riscv_vfirst_m_b1(__riscv_vmseq_vx_u8m8_b1(v, character, vl), vl);
        if (idx >= 0)
            return src + idx;
    }
    return end;
}
