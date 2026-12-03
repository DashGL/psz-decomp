// FUN_02064a84 - readable. matched: src/arm9/FUN_02064a84.c
/* Clear a 1-based child slot's block entry buffer and received-block bitmask. */
#include "psz_nitro_arm_v3.h"

void MBi_ClearChildBlockEntry(s32 child_aid)
{
    if (!g_MbFileInfoWork.table)
        return;
    child_aid--;
    MI_CpuFill8(g_MbFileInfoWork.table->entries[child_aid], 0, MB_BLOCK_ENTRY_CLEAR_SIZE);
    g_MbFileInfoWork.table->recv_flags[child_aid] = 0;
}
