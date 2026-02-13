#include <riscv_vector.h>
#include <cstdint>

void volk_64u_popcnt(uint64_t* ret, const uint64_t value)
{
    *ret = __riscv_vcpop(__riscv_vreinterpret_b2(__riscv_vmv_s_x_u64m1(value, 1)), 64);
}
