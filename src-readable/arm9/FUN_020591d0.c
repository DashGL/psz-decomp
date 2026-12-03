// FUN_020591d0 - readable. matched: src/arm9/FUN_020591d0.c
/* Copy bytes directly from src to dst for flat memory archive transfers. */
#include "psz_nitro_arm_v4.h"

s32 FSi_CopyMemoryCore(void *unused_arc, void *dst, const void *src, u32 len)
{
    MI_CpuCopy8(src, dst, len);
    return 0;
}
