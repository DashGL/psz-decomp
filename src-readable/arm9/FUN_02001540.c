// FUN_02001540 - readable. matched: src/arm9/FUN_02001540.c
/* Fill count bytes of dest with byte value via the core fill routine and return dest (memset). */
#include <psz_sdk_arm_v3.h>

void *MSL_MemSet(void *dest, s32 value, u32 count)
{
    MSL_FillMem(dest, value, count);
    return dest;
}
