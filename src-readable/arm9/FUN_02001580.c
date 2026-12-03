// FUN_02001580 - readable. matched: src/arm9/FUN_02001580.c
/* Scan backward through count bytes of buf for the last byte matching value (memrchr). */
#include <psz_sdk_arm_v3.h>

void *MSL_MemRChr(const u8 *buf, u32 value, u32 count)
{
    u32 target = value & 255u;

    buf += count;
    if (count) {
        do {
            if (*--buf == target)
                return SDK_V3_PTR(buf);
        } while (--count);
    }
    return 0;
}
