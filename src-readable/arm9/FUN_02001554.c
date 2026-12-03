// FUN_02001554 - readable. matched: src/arm9/FUN_02001554.c
/* Scan forward through count bytes of buf for the first byte matching value (memchr). */
#include <psz_sdk_arm_v3.h>

void *MSL_MemChr(const u8 *buf, u32 value, u32 count)
{
    u32 target = value & 255u;

    if (count) {
        do {
            if (*buf++ == target)
                return SDK_V3_PTR(buf - 1);
        } while (--count);
    }
    return 0;
}
