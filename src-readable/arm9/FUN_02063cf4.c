// FUN_02063cf4 - readable. matched: src/arm9/FUN_02063cf4.c
/* Check whether Multiboot parent/child MP packet sizes and child count fit in the 5600us budget. */
#include "psz_nitro_arm_v3.h"

u32 MBi_CheckMpPacketBudget(u32 parent_size, u32 child_size, u32 max_children)
{
    u32 total_us;
    if (parent_size > MB_MP_PARENT_SIZE_MAX || parent_size < MB_MP_PARENT_SIZE_MIN)
        return FALSE;
    if (child_size > MB_MP_CHILD_SIZE_MAX || child_size < MB_MP_CHILD_SIZE_MIN)
        return FALSE;
    total_us = ((parent_size + 38) * 4 + 330) + max_children * ((child_size + 32) * 4 + 112);
    return N3_S32(total_us) < MB_MP_FRAME_BUDGET_LIMIT;
}
