// FUN_0200823c - readable. matched: src/arm9/FUN_0200823c.c
/* Count the number of set bits in a 64-bit unsigned integer using SWAR bit reduction. */
#include <psz_sdk_arm_v3.h>

u32 MSL_PopCount64(u64 value)
{
    value -= (value >> 1) & 0x5555555555555555ULL;
    value = (value & 0x3333333333333333ULL) + ((value >> 2) & 0x3333333333333333ULL);
    value = (value + (value >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    value += value >> 8;
    value += value >> 16;
    return SDK_V3_U32(value + (value >> 32)) & 255u;
}
