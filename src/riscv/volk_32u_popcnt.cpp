#include <riscv_vector.h>
#include <cstdint>

void volk_32u_popcnt(uint32_t* ret, const uint32_t value)
{
    *ret = __riscv_vcpop(__riscv_vreinterpret_b4(__riscv_vmv_s_x_u64m1(value, 1)), 32);
}
