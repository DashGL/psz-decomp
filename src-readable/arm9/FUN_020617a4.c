// FUN_020617a4 - readable. matched: src/arm9/FUN_020617a4.c
/* Clamp a cloneboot address interval to [0x4000, 0x8000] and range bounds, then zero or copy it. */
#include "psz_nitro_arm_v5.h"

void MBi_ProcessSegmentRange(MBClonebootRange *range, u32 start, u32 end, s32 zero_fill)
{
    if (start < MB_CLONEBOOT_RANGE_START)
        start = MB_CLONEBOOT_RANGE_START;
    if (end > MB_CLONEBOOT_RANGE_END)
        end = MB_CLONEBOOT_RANGE_END;
    if (start < range->base)
        start = range->base;
    if (end > range->base + range->size)
        end = range->base + range->size;
    if (start >= end)
        return;
    if (zero_fill)
        MI_CpuFill8(N5_PTR(range->src + start), 0, end - start);
    else
        MI_CpuCopy8(N5_CONST_PTR(range->dst + start), N5_PTR(range->src + start), end - start);
}
