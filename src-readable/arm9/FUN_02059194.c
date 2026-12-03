// FUN_02059194 - readable. matched: src/arm9/FUN_02059194.c
/* Default memory-archive read callback: copy bytes from archive base + offset into dst. */
#include "psz_nitro_arm_v4.h"

s32 FSi_ReadMemoryCore(FSArchiveDetail *arc, void *dst, u32 pos, u32 len)
{
    MI_CpuCopy8(N4_ADDR_ADD(arc->base, pos), dst, len);
    return 0;
}
