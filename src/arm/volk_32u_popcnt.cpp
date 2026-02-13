#include <arm_neon.h>
#include <cstdint>

void volk_32u_popcnt(uint32_t* ret, const uint32_t value)
{
    uint8x8_t input = vreinterpret_u8_u32(vdup_n_u32(value));
    uint8x8_t counts = vcnt_u8(input);
    uint16x4_t sum16 = vpaddl_u8(counts);
    uint32x2_t sum32 = vpaddl_u16(sum16);
    *ret = vget_lane_u32(sum32, 0);
}
