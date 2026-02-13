#include <arm_neon.h>
#include <cstdint>

void volk_64u_popcnt(uint64_t* ret, const uint64_t value)
{
    uint8x8_t input_val = vreinterpret_u8_u64(vcreate_u64(value));
    uint8x8_t count8x8_val = vcnt_u8(input_val);
    *ret = vaddlv_u8(count8x8_val);
}
