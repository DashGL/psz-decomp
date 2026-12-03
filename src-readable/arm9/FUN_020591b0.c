// FUN_020591b0 - readable. matched: src/arm9/FUN_020591b0.c
/* Default memory-archive write callback: copy bytes from src into archive base + offset. */
#include "psz_nitro_arm_v4.h"

s32 FSi_WriteMemoryCore(FSArchiveDetail *arc, const void *src, u32 pos, u32 len)
{
    MI_CpuCopy8(src, N4_ADDR_ADD(arc->base, pos), len);
    return 0;
}
