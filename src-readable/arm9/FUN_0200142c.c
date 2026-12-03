// FUN_0200142c - readable. matched: src/arm9/FUN_0200142c.c
/* Write a single encoded byte to dst if non-null and return the byte count written. */
#include <psz_sdk_arm_v3.h>

s32 MSL_StoreSingleByte(u8 *dst, u32 value)
{
    if (!dst)
        return 0;
    *dst = SDK_V3_U8(value);
    return 1;
}
